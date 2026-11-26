#include "UpdateCharacterPositionDbJob.h"

const wchar_t* UpdateCharacterPositionDbJob::GetQuery()
{
    return L"{Call SP_UpdateCharacterPosition (?, ?, ?, ?, ?, ?)}";
}

void UpdateCharacterPositionDbJob::BindParameters(SQLHSTMT hStmt)
{
    ::SQLBindParameter(
        hStmt,
        1,
        SQL_PARAM_INPUT,
        SQL_C_SBIGINT,
        SQL_BIGINT,
        0,
        0,
        &_characterId,
        0,
        &_characterIdLen
        );

    ::SQLBindParameter(
        hStmt,
        2,
        SQL_PARAM_INPUT,
        SQL_C_SLONG,
        SQL_INTEGER,
        0,
        0,
        &_mapId,
        0,
        &_mapIdLen
    );

    ::SQLBindParameter(
        hStmt,
        3,
        SQL_PARAM_INPUT,
        SQL_C_FLOAT,
        SQL_FLOAT,
        0,
        0,
        &_position.posx,
        0,
        &_posXLen
    );

    ::SQLBindParameter(
        hStmt,
        4,
        SQL_PARAM_INPUT,
        SQL_C_FLOAT,
        SQL_FLOAT,
        0,
        0,
        &_position.posy,
        0,
        &_posYLen
    );

    ::SQLBindParameter(
        hStmt,
        5,
        SQL_PARAM_INPUT,
        SQL_C_FLOAT,
        SQL_FLOAT,
        0,
        0,
        &_position.posz,
        0,
        &_posZLen
    );

    ::SQLBindParameter(
        hStmt,
        6,
        SQL_PARAM_INPUT,
        SQL_C_FLOAT,
        SQL_FLOAT,    
        0,
        0,
        &_position.yaw,
        0,
        &_yawLen
    );
}

void UpdateCharacterPositionDbJob::Excute(DbConnection* conn)
{
    BindParameters(conn->GetStmtHandle());

    if (conn->Prepare(GetQuery()) && conn->ExcutePrepared() && conn->Fetch())
    {
		int result = conn->GetIntData(1);

        if (result == 1)
        {
            return;
        }
    }
}
