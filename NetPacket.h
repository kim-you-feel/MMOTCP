#pragma once

struct st_SESSION;
struct st_CHARACTER;
class CPacket;

bool netPacket_MoveStart(st_SESSION* session, CPacket* recv_packet);
bool netPacket_MoveStop(st_SESSION* session, CPacket* recv_packet);
bool netPacket_Attack1(st_SESSION* session, CPacket* recv_packet);
bool netPacket_Attack2(st_SESSION* session, CPacket* recv_packet);
bool netPacket_Attack3(st_SESSION* session, CPacket* recv_packet);
bool netPacket_Echo(st_SESSION* session, CPacket* recv_packet);

void SyncCheck(st_CHARACTER* tmp_char, short* X, short* Y);
void SectorUpdate();