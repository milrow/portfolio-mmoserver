#pragma once

#include "InternalJob.h"
#include "DbManager.h"
#include "ObjectManager.h"
#include "UpdateCharacterPositionDbJob.h"

using namespace std;

class SaveDirtyPlayerPositionsJob : public InternalJob
{


public:
	~SaveDirtyPlayerPositionsJob() {}
	void Excute() override;
};

