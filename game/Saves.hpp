#include "game/platform.h"
#define EEPROM_START_CHECK 500
#define EEPROM_START_LEVEL EEPROM_START_CHECK + 2
#define EEPROM_START_SCORE EEPROM_START_LEVEL + 1

byte toplevel = 1;
uint32_t topscore = 0;

void saveEEPROM() {
    save_write(EEPROM_START_LEVEL, toplevel);
    for(uint8_t i = 0; i < sizeof(topscore); i++) {
        save_write(EEPROM_START_SCORE + i, (uint8_t)(topscore >> (i * 8)));
    }
    save_commit();
}

void initEEPROM() {
    byte c1 = save_read(EEPROM_START_CHECK);
    byte c2 = save_read(EEPROM_START_CHECK + 1);

    if(c1 == 0x20 && c2 == 0x82) {
        toplevel = save_read(EEPROM_START_LEVEL);
        topscore = 0;
        for(uint8_t i = 0; i < sizeof(topscore); i++) {
            topscore |= (uint32_t)save_read(EEPROM_START_SCORE + i) << (i * 8);
        }

    } else {
        save_write(EEPROM_START_CHECK, 0x20);
        save_write(EEPROM_START_CHECK + 1, 0x82);
        saveEEPROM();
    }
}
