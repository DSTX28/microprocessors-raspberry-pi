// Host-side stand-in for wiringPiI2C (build check only).
#pragma once
inline int wiringPiI2CSetup(int) { return 3; }
inline int wiringPiI2CWrite(int, int) { return 0; }
inline int wiringPiI2CWriteReg16(int, int, int) { return 0; }
inline int wiringPiI2CReadReg16(int, int) { return 0; }
