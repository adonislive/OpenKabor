/* The search of find_object_order_gfx.py: an order of the objects with which the linker's sort puts the wanted copy of every group of
   identical functions first.
     find_object_order_gfx IN OUT SEED SECONDS
   IN   entries, objects, groups; for each entry its key and its object; for each object 1 if it may move; for each group the number of members and
        of wanted ones, 1 if its kept copy must stand behind the one of the group before (0: any), then the entry numbers of both. Copies that
        can be wanted are in objects that don't move, so a higher number stands further back.
   OUT  "score wrong" and the objects in the best order so far
   Exit 0 = no group is wrong, 1 = the time is over, 2 = the input does not fit.

   One step swaps one to three pairs of objects, sorts all entries as the linker does and looks which member of each group comes first. A worse
   order is taken now and then, so that the search gets out of dead ends. A group that stays wrong weighs more with every round; without that
   the last few groups never come right. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef unsigned int u32;
#define ENTRIES 20000       /* below 65536: an entry's number stands in the low half of a sorted word */
#define OBJECTS 5000
#define GROUPS 1000
#define NONE (1 << 30)

static int nEntries, nObjects, nGroups, nKeys, nMovable, nWrong;
static u32 key[ENTRIES], keys[ENTRIES], word[ENTRIES], a[ENTRIES];
static int owner[ENTRIES], dense[ENTRIES], place[ENTRIES], nextWanted[ENTRIES + 1];
static int first[OBJECTS + 1], movable[OBJECTS], order[OBJECTS], slot[OBJECTS];
static int *member[GROUPS], *wanted[GROUPS], nMember[GROUPS], nWanted[GROUPS], behind[GROUPS], wrong[GROUPS];
static double weight[GROUPS];
static u32 seedState;

static int compareKeys(const void* x, const void* y)
{
    u32 p = *(const u32*)x, q = *(const u32*)y;
    return p < q ? -1 : p > q;
}

static u32 randomNumber(void)
{
    seedState = seedState * 1664525 + 1013904223;
    return seedState >> 8;
}

/* The C library's qsort (median of three, selection sort up to 8), which the linker uses; it mixes entries with the same key, and which one
   comes first is what this is all about. The key is the high half of a word. A stretch without a key of any group is left unsorted. */
static void sortEntries(void)
{
    int los[64], his[64], sp = 0, lo = 0, hi = nEntries - 1;
    int klos[64], khis[64], klo = 0, khi = nKeys - 1;

    for (;;) {
        int size = hi - lo + 1;
        if (nextWanted[klo] > khi) {
            ;
        } else if (size <= 8) {
            while (hi > lo) {
                u32 *m = a + lo, *p, *z = a + hi, t;
                for (p = m + 1; p <= z; p++)
                    if ((*p >> 16) > (*m >> 16))
                        m = p;
                t = *m; *m = *z; *z = t;
                hi--;
            }
        } else {
            int mid = lo + size / 2, l, h;
            u32 t, pivot, limit;
            if ((a[lo] >> 16) > (a[mid] >> 16)) { t = a[lo]; a[lo] = a[mid]; a[mid] = t; }
            if ((a[lo] >> 16) > (a[hi] >> 16)) { t = a[lo]; a[lo] = a[hi]; a[hi] = t; }
            if ((a[mid] >> 16) > (a[hi] >> 16)) { t = a[mid]; a[mid] = a[hi]; a[hi] = t; }
            pivot = a[mid] >> 16;
            limit = (pivot + 1) << 16;      /* key <= pivot is the same as word < limit */
            l = lo;
            h = hi;
            for (;;) {
                if (mid > l) {
                    do l++; while (l < mid && a[l] < limit);
                }
                if (mid <= l) {
                    do l++; while (l <= hi && a[l] < limit);
                }
                do h--; while (h > mid && a[h] >= limit);
                if (h < l)
                    break;
                t = a[l]; a[l] = a[h]; a[h] = t;
                if (mid == h)
                    mid = l;
            }
            h++;
            if (mid < h) {
                do h--; while (h > mid && (a[h] >> 16) == pivot);
            }
            if (mid >= h) {
                do h--; while (h > lo && (a[h] >> 16) == pivot);
            }
            if (h - lo >= hi - l) {
                if (lo < h) { los[sp] = lo; his[sp] = h; klos[sp] = klo; khis[sp++] = pivot; }
                if (l < hi) { lo = l; klo = pivot; continue; }
            } else {
                if (l < hi) { los[sp] = l; his[sp] = hi; klos[sp] = pivot; khis[sp++] = khi; }
                if (lo < h) { hi = h; khi = pivot; continue; }
            }
        }
        if (!sp)
            break;
        sp--;
        lo = los[sp];
        hi = his[sp];
        klo = klos[sp];
        khi = khis[sp];
    }
}

/* the sum of the weights of the groups in which another member than a wanted one comes first, or a wanted one that stands in front of the
   copy the group before keeps */
static double score(void)
{
    int i, j, k, n = 0, last = -1;
    double sum = 0;

    for (i = 0; i < nObjects; i++)
        for (j = first[order[i]]; j < first[order[i] + 1]; j++)
            a[n++] = word[j];
    sortEntries();
    for (i = 0; i < nEntries; i++)
        place[a[i] & 0xffff] = i;
    nWrong = 0;
    for (k = 0; k < nGroups; k++) {
        int best = NONE, before = 0, kept = 0;
        for (i = 0; i < nWanted[k]; i++)
            if (place[wanted[k][i]] < best) {
                kept = wanted[k][i];
                best = place[kept];
            }
        for (i = 0; i < nMember[k]; i++)
            before += place[member[k][i]] < best;
        if (!before && behind[k] && kept < last)
            before = 1;
        last = kept;
        if (before) {
            nWrong++;
            sum += weight[k] * (0.5 + (double)before / nMember[k]);
        }
        wrong[k] = before;
    }
    return sum;
}

static int readInput(const char* path)
{
    FILE* f = fopen(path, "r");
    int i, j, o = -1;

    if (!f || fscanf(f, "%d %d %d", &nEntries, &nObjects, &nGroups) != 3 || nEntries > ENTRIES || nObjects >= OBJECTS || nGroups > GROUPS)
        return 0;
    for (i = 0; i < nEntries; i++) {
        if (fscanf(f, "%u %d", &key[i], &owner[i]) != 2)
            return 0;
        while (o < owner[i])
            first[++o] = i;
    }
    while (o < nObjects)
        first[++o] = nEntries;
    for (i = 0; i < nObjects; i++) {
        fscanf(f, "%d", &movable[i]);
        order[i] = i;
        if (movable[i])
            slot[nMovable++] = i;
    }
    for (i = 0; i < nGroups; i++) {
        if (fscanf(f, "%d %d %d", &nMember[i], &nWanted[i], &behind[i]) != 3)
            return 0;
        member[i] = (int*)malloc(4 * nMember[i]);
        wanted[i] = (int*)malloc(4 * nWanted[i]);
        for (j = 0; j < nMember[i]; j++)
            fscanf(f, "%d", &member[i][j]);
        for (j = 0; j < nWanted[i]; j++)
            if (fscanf(f, "%d", &wanted[i][j]) != 1)
                return 0;
        weight[i] = 1.0;
    }
    fclose(f);

    /* the keys as numbers without gaps, and for each the next one a group has */
    memcpy(keys, key, sizeof(u32) * nEntries);
    qsort(keys, nEntries, sizeof(u32), compareKeys);
    for (i = 0; i < nEntries; i++)
        if (!nKeys || keys[i] != keys[nKeys - 1])
            keys[nKeys++] = keys[i];
    for (i = 0; i < nEntries; i++) {
        dense[i] = (u32*)bsearch(&key[i], keys, nKeys, sizeof(u32), compareKeys) - keys;
        word[i] = dense[i] << 16 | i;
    }
    for (i = 0; i <= nKeys; i++)
        nextWanted[i] = NONE;
    for (i = 0; i < nGroups; i++)
        for (j = 0; j < nMember[i]; j++)
            nextWanted[dense[member[i][j]]] = dense[member[i][j]];
    for (i = nKeys - 1; i >= 0; i--)
        if (nextWanted[i] != i)
            nextWanted[i] = nextWanted[i + 1];
    return nMovable > 1;
}

static void writeOrder(const char* path, double s)
{
    FILE* f = fopen(path, "w");
    int i;
    fprintf(f, "%g %d\n", s, nWrong);
    for (i = 0; i < nObjects; i++)
        fprintf(f, "%d\n", order[i]);
    fclose(f);
}

int main(int argc, char** argv)
{
    int i, best = NONE, seed;
    double now, seconds, scale;
    unsigned long tries = 0;
    time_t start = time(NULL);

    if (argc != 5 || !readInput(argv[1])) {
        printf("the input does not fit\n");
        return 2;
    }
    seed = atoi(argv[3]);
    seconds = atof(argv[4]);
    scale = 0.05 + 0.02 * (seed % 8);
    seedState = seed * 7919 + 13;
    now = score();
    while (best && (tries % 256 || time(NULL) - start < seconds)) {
        int p[3], q[3], t, pairs = 1 + randomNumber() % 3;
        double s;
        for (i = 0; i < pairs; i++) {
            do {
                p[i] = slot[randomNumber() % nMovable];
                q[i] = slot[randomNumber() % 2 ? randomNumber() % nMovable : (randomNumber() % 40 + p[i] * nMovable / nObjects) % nMovable];
            } while (dense[first[order[p[i]]]] == dense[first[order[q[i]]]]);       /* the same key: the sort would not see it */
            t = order[p[i]]; order[p[i]] = order[q[i]]; order[q[i]] = t;
        }
        s = score();
        tries++;
        if (s <= now || exp((now - s) / scale) * 32768 > (randomNumber() & 32767)) {
            now = s;
            if (nWrong < best) {
                best = nWrong;
                writeOrder(argv[2], s);
            }
        } else {
            for (i = pairs - 1; i >= 0; i--) {
                t = order[p[i]]; order[p[i]] = order[q[i]]; order[q[i]] = t;
            }
        }
        if (tries % 200 == 0) {
            score();
            for (i = 0; i < nGroups; i++) {
                weight[i] = wrong[i] ? weight[i] * 1.15 : weight[i] * 0.98 + 0.02;
                if (weight[i] > 1e6)
                    weight[i] = 1e6;
            }
            now = score();
        }
    }
    printf("%d wrong after %lu tries, %d s\n", best, tries, (int)(time(NULL) - start));
    return best != 0;
}
