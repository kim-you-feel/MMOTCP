#pragma once
#include <WinSock2.h>

struct cAutoClear;
struct st_SESSION;
struct st_SECTOR_AROUND;
struct st_CHARACTER;
class CPacket;

// Struct
void LoadData();
void netIOProcess();
void netStartUP();
void Update();

// Main Update
void GetSectorAround(int iSectorX, int iSectorY, st_SECTOR_AROUND* pSectorAround);
void SectorMove(st_CHARACTER* character);
void DiagonalMove(BYTE byMoveDirection, st_CHARACTER* character);
void StraightMove(BYTE byMoveDirection, st_CHARACTER* character);
void AddSector(int tmpX, int tmpY, st_CHARACTER* character);
void DeleteSector(int tmpX, int tmpY, st_CHARACTER* character);
void DamageSector(st_CHARACTER* tmp_char, int rangeX, int rangeY, int damage);
void DeleteCharacter(st_SESSION* session);
bool CharacterMoveCheck(short X, short Y);

// NetProc
bool PacketProc(st_SESSION* session, unsigned char type, CPacket* packet);

void netProc_Accept();
void netProc_CreateCharacter(SOCKET* clientSocket, int SetNum);
void netProc_Recv(st_SESSION* session);
void netProc_Send(st_SESSION* session);

// SendPacket
void SendPacket_Around(st_SESSION* pSession, CPacket* pPacket, bool bSendMe = false);
void SendPacket_Unicast(st_SESSION* pSession, CPacket* pPacket);
void SendPacket_SectorOne(int iSectorX, int iSectorY, CPacket* pPacket, st_SESSION* pExceptSession);

// Log
void Log(WCHAR* szString, int LogLevel);
void SectorLog();


