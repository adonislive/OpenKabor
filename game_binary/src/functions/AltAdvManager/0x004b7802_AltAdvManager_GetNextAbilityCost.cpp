// 0x004b7802 AltAdvManager_GetNextAbilityCost
// MMOBUGS's list, Mac (__ZN13AltAdvManager18GetNextAbilityCostEss) and PPC name it, the same signature; ours was
// CalculateAbilityPointCost. It works out the cost of the ability's next rank from its type and cost per rank. Callers:
// TotalPointsInSkill 0x004b78a9, CanTrainAbility 0x004b812a, CAAWnd::Update 0x0040132e, EQ_Main::drawAltAdvance 0x00453e94.
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
int AltAdvManager::GetNextAbilityCost(short currentRank, short abilityId)   // 0x004b7802
{
    int pointCost = 0;
    int rankInterval;
    short costType;
    AltAdvEntry* data;
    int nextRank;

    data = Abilities[abilityId];
    if (data->MaxRank == 1) goto returnW12;
    if (data->CostPerRank == 1) goto returnW12;
    if (data->Type < 4) {
        pointCost = (currentRank + 1) * data->CostPerRank;
        goto end;
    }

    costType = data->CostType;
    switch (costType) {
    case 1:
        if (currentRank != 0) {
            rankInterval = data->RanksPerLevel;
            nextRank = currentRank + 1;
            if (currentRank % rankInterval) {
                pointCost = nextRank / rankInterval + 1;
                goto end;
            }
            pointCost = nextRank / rankInterval + data->CostStep + 1;
            goto end;
        }
        break;
    case 2:
        break;
    case 3:
        pointCost = data->Cost + currentRank + 1;
        goto end;
    case 4:
        if (currentRank != 0) {
            ++currentRank;
            nextRank = *(volatile short*)&currentRank;
            pointCost = data->Cost;
            if (nextRank <= 1) goto end;
            pointCost += data->CostStep * (nextRank - 1);
            goto end;
        }
        break;
    default:
        goto end;
    }

returnW12:
    pointCost = data->Cost;
end:
    return pointCost;
}
