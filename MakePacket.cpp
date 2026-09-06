#include "MakePacket.h"
#include "ToolFunction.h"
#include "StructSet.h"

extern int packetCountArr[15];

void mpCreateMyCharacter(CPacket* packet, unsigned int ID, unsigned char Direction, unsigned short X, unsigned short Y, char HP)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 10;
	header.byType = dfPACKET_SC_CREATE_MY_CHARACTER;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << Direction;
	*packet << X;
	*packet << Y;
	*packet << HP;

	packetCountArr[0]++;

}


void mpCreateOhterCharacter(CPacket* packet, unsigned int ID, unsigned char Direction, unsigned short X, unsigned short Y, char HP)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 10;
	header.byType = dfPACKET_SC_CREATE_OTHER_CHARACTER;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << Direction;
	*packet << X;
	*packet << Y;
	*packet << HP;

	packetCountArr[1]++;

}

void mpMoveStart(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_MOVE_START;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << direction;
	*packet << X;
	*packet << Y;

	packetCountArr[2]++;
}

void mpMoveStop(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_MOVE_STOP;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << direction;
	*packet << X;
	*packet << Y;

	packetCountArr[3]++;
}

void mpDeleteCharacter(CPacket* packet, unsigned int ID)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 4;
	header.byType = dfPACKET_SC_DELETE_CHARACTER;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));
	*packet << ID;

	packetCountArr[4]++;
}

void mpAttack1(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_ATTACK1;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << direction;
	*packet << X;
	*packet << Y;

	packetCountArr[5]++;
}

void mpAttack2(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_ATTACK2;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << direction;
	*packet << X;
	*packet << Y;

	packetCountArr[6]++;
}

void mpAttack3(CPacket* packet, unsigned int ID, unsigned char direction, unsigned short X, unsigned short Y)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_ATTACK3;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << direction;
	*packet << X;
	*packet << Y;

	packetCountArr[7]++;
}

void mpDamage(CPacket* packet, unsigned int AttackID, unsigned int DamageID, char DamageHP)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 9;
	header.byType = dfPACKET_SC_DAMAGE;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << AttackID;
	*packet << DamageID;
	*packet << DamageHP;


	packetCountArr[8]++;
}

void mpEcho(CPacket* packet, long time)
{
	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 4;
	header.byType = dfPACKET_SC_ECHO;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << time;

	packetCountArr[9]++;
}

void mpSync(CPacket* packet, unsigned int ID, unsigned short X, unsigned short Y)
{

	PACKET_HEADER header;
	header.byCode = dfPACKET_CODE;
	header.bySize = 8;
	header.byType = dfPACKET_SC_SYNC;
	packet->Clear();
	packet->PutData((char*)&header, sizeof(header));

	*packet << ID;
	*packet << X;
	*packet << Y;

	packetCountArr[10]++;

}
