/* 0x10080590 t3dSetCensorship: turns censorship on (not 0) or off. While it is on, _t3dDefineActor 0x1000b760 leaves the sprites out of actors
   whose tag begins with one of eleven names: meat of elves, ogres and dwarves, heads on stakes, brains in jars and the like. */
extern int bCensorship;   /* 0x10a4fa74 */

void t3dSetCensorship(int on)
{
    bCensorship = on;   /* 0x10a4fa74 */
}
