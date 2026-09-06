#pragma once
class CPacket;

void mpCreateMyCharacter(CPacket* packet, unsigned int ID, unsigned char Direction, unsigned short X, unsigned short Y, char HP);
void mpCreateOhterCharacter(CPacket* packet, unsigned int ID, unsigned char Direction, unsigned short X, unsigned short Y, char HP);
void mpMoveStart(CPacket* packet, unsigned int ID, unsigned char direction,unsigned short X, unsigned short Y);
void mpMoveStop(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y);
void mpDeleteCharacter(CPacket* packet, unsigned int ID);
void mpAttack1(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y);
void mpAttack2(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y);
void mpAttack3(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y);
void mpDamage(CPacket* packet, unsigned int AttackID, unsigned int DamageID, char DamageHP);
void mpEcho(CPacket* packet, long time);
void mpSync(CPacket* packet, unsigned int ID, unsigned short X, unsigned short Y);

