#include "SaveDirtyPlayerPositionsJob.h"

void SaveDirtyPlayerPositionsJob::Excute()
{
	vector<PlayerPositionSnapshot> dirtyPositions = ObjectManager::GetInstance().FlushDirtyPlayerPositions();
	for (const auto& snapshot : dirtyPositions)
	{
		shared_ptr<UpdateCharacterPositionDbJob> dbJob = make_shared<UpdateCharacterPositionDbJob>();
		dbJob->_characterId = snapshot.characterId;
		dbJob->_mapId = 1; // Assuming mapId is 1 for now, you may want to get it from the player object
		dbJob->_position = snapshot.position;
		DbManager::GetInstance().PushJob(dbJob);
	}

}
