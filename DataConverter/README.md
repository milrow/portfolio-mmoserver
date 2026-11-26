# Game Data Converter

This tool converts Google Sheets CSV exports into FlatBuffers binaries for the server.

## Folder Layout

```text
DataConverter/
  ConvertGameData.bat
  convert_game_data.py
  GameData/
    Monster.fbs
    Csv/
      Monster.csv
    Json/
      Monster.json
    Bin/
      Monster.bin

Src/
  GeneratedFlatBuffers/
    Monster_generated.h
```

## Workflow

1. Edit data in Google Sheets.
2. Download it as CSV.
3. Save the file as `DataConverter/GameData/Csv/<SchemaName>.csv`.
4. Run `DataConverter/ConvertGameData.bat`.
5. Use the generated `.bin` file from `DataConverter/GameData/Bin`.
6. Include the generated C++ header from `Src/GeneratedFlatBuffers`.

## Rules

- The CSV file name must match the `.fbs` schema name.
- CSV headers must match the row table field names in the `.fbs` file.
- The root table must contain one vector field, such as `monsters:[Monster]`.
- The converter supports scalar fields: `bool`, integer types, `float`, `double`, and `string`.

Example:

```text
Monster.fbs -> Csv/Monster.csv -> Json/Monster.json -> Bin/Monster.bin
```

# 게임 데이터 변환기

이 도구는 Google Sheets에서 내려받은 CSV 파일을 서버에서 빠르게 읽을 수 있는 FlatBuffers 바이너리 파일로 변환합니다.

## 폴더 구조

```text
DataConverter/
  ConvertGameData.bat          실행용 배치 파일
  convert_game_data.py         실제 변환 스크립트
  GameData/
    Monster.fbs                FlatBuffers 스키마
    Csv/
      Monster.csv              Google Sheets에서 내려받은 원본 CSV
    Json/
      Monster.json             flatc 입력용 중간 JSON
    Bin/
      Monster.bin              서버가 읽을 최종 바이너리

Src/
  GeneratedFlatBuffers/
    Monster_generated.h        C++에서 Monster.bin을 읽기 위한 생성 헤더
```

## 작업 흐름

1. Google Sheets에서 게임 데이터를 작성합니다.
2. CSV 형식으로 다운로드합니다.
3. CSV 파일을 `DataConverter/GameData/Csv/<스키마이름>.csv`에 저장합니다.
4. `DataConverter/ConvertGameData.bat`을 실행합니다.
5. 생성된 `.bin` 파일을 `DataConverter/GameData/Bin`에서 사용합니다.
6. 서버 C++ 코드에서는 `Src/GeneratedFlatBuffers`에 생성된 헤더를 include해서 읽습니다.

## 규칙

- CSV 파일 이름은 `.fbs` 파일 이름과 같아야 합니다.
- CSV 첫 줄의 컬럼 이름은 `.fbs`의 데이터 필드 이름과 같아야 합니다.
- root table은 `monsters:[Monster]`처럼 하나의 벡터 필드를 가져야 합니다.
- 현재 변환기는 `bool`, 정수 타입, `float`, `double`, `string` 같은 기본 타입을 지원합니다.

예시:

```text
Monster.fbs -> Csv/Monster.csv -> Json/Monster.json -> Bin/Monster.bin
```

## Monster 예시

`Monster.fbs`:

```fbs
namespace GameData;

table Monster
{
    id:uint;
    name:string;
    max_hp:int;
    max_mp:int;
    attack:int;
    move_speed:float;
    exp:int;
}

table MonsterTable
{
    monsters:[Monster];
}

root_type MonsterTable;
file_identifier "MONS";
```

`Csv/Monster.csv`:

```csv
id,name,max_hp,max_mp,attack,move_speed,exp
1001,Slime,50,10,8,2.5,10
1002,Wolf,120,20,18,3.2,35
```

변환 결과:

```text
Json/Monster.json
Bin/Monster.bin
Src/GeneratedFlatBuffers/Monster_generated.h
```

## 역할 정리

```text
.fbs
  데이터 구조 정의

CSV
  사람이 편집하는 원본 데이터

JSON
  flatc가 바이너리로 변환하기 전에 사용하는 중간 데이터

.bin
  서버 런타임에서 실제로 읽는 최종 데이터

*_generated.h
  C++ 코드에서 .bin 데이터를 읽기 위한 생성 코드
```
