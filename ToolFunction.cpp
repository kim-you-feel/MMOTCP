#include "ToolFunction.h"
#include <map>

extern std::map<int, st_CHARACTER*> g_CharacterMap;


st_CHARACTER* FindCharacter(int ID)
{
	std::map<int, st_CHARACTER*>::iterator it;
	it = g_CharacterMap.find(ID);
	if (it != g_CharacterMap.end())
	{
		return it->second;
	}

	return nullptr;
}

