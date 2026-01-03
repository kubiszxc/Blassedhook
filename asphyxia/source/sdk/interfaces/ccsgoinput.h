#pragma once

#include "../../utilities/memory.h"
#include "../datatypes/usercmd.h"

#define MULTIPLAYER_BACKUP 150
class c_aggregate_object_data
{
public:
	char pad_0000[4]; //0x0000
	int count; //0x0004
	char pad_0008[40]; //0x0008
	int index; //0x0030
}; //Size: 0x0034

class CAggregateSceneObject
{
public:
	unsigned char pad_0[0xE4]; // 0x0 - 0xE3
	float red; // 0xE4
	float green; // 0xE8
	float blue; // 0xEC
};
class c_aggregate_object_array
{
public:
	void* object; //0x0000
	c_aggregate_object_data* data; //0x0008
};


struct CSkyBoxObjectDesc
{

	char  pad1[0xC8];
	Vector_t  skyColor;      // 0x128
	float intensity;     // 0x130
	int   skyType;       // 0x134

};
class CTinyMoveStepData
{
public:
	float flWhen;
	MEM_PAD(0x4);
	std::uint64_t nButton;
	bool bPressed;
	MEM_PAD(0x7);
};

class CMoveStepButtons
{
public:
	std::uint64_t nKeyboardPressed;
	std::uint64_t nMouseWheelheelPressed;
	std::uint64_t nUnPressed;
	std::uint64_t nKeyboardCopy;
};

class CExtendedMoveData : public CMoveStepButtons
{
public:
	float flForwardMove;
	float flSideMove;
	float flUpMove;
	std::int32_t nMouseDeltaX;
	std::int32_t nMouseDeltaY;
	std::int32_t nAdditionalStepMovesCount;
	CTinyMoveStepData tinyMoveStepData[12];
	Vector_t vecViewAngle;
	std::int32_t nTargetHandle;
};

class CCSGOInput
{
public:
	MEM_PAD(0x250);
	CUserCmd arrCommands[MULTIPLAYER_BACKUP];
	MEM_PAD(0x99);
	bool bInThirdPerson;
	MEM_PAD(0x6);
	QAngle_t angThirdPersonAngles;
	MEM_PAD(0xE);
	std::int32_t nSequenceNumber;
	double dbSomeTimer;
	CExtendedMoveData currentMoveData;
	std::int32_t nWeaponSwitchTick;
	MEM_PAD(0x1C4);
	CExtendedMoveData* pExtendedMoveData;
	MEM_PAD(0x48);
	std::int32_t nAttackStartHistoryIndex1;
	std::int32_t nAttackStartHistoryIndex2;
	std::int32_t nAttackStartHistoryIndex3;

	CUserCmd* GetUserCmd()
	{
		return &arrCommands[nSequenceNumber % MULTIPLAYER_BACKUP];
	}

	void SetViewAngle(QAngle_t& angView)
	{
		using fnSetViewAngle = std::int64_t(CS_FASTCALL*)(void*, std::int32_t, QAngle_t&);
		static auto oSetViewAngle = reinterpret_cast<fnSetViewAngle>(MEM::FindPattern(CLIENT_DLL, CS_XOR("85 D2 75 3D 48 63 81 ? ? ? ?")));

#ifdef CS_PARANOID
		CS_ASSERT(oSetViewAngle != nullptr);
#endif

		oSetViewAngle(this, 0, std::ref(angView));
	}

	QAngle_t GetViewAngles()
	{
		using fnGetViewAngles = std::int64_t(CS_FASTCALL*)(CCSGOInput*, std::int32_t); 
		static auto oGetViewAngles = reinterpret_cast<fnGetViewAngles>(MEM::FindPattern(CLIENT_DLL, CS_XOR("4C 8B C1 85 D2 74 08 48 8D 05 ? ? ? ? C3")));

#ifdef CS_PARANOID
		CS_ASSERT(oGetViewAngles != nullptr);
#endif

		return *reinterpret_cast<QAngle_t*>(oGetViewAngles(this, 0));
	}
};