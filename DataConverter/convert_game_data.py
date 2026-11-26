import argparse
import csv
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parents[1]
GAME_DATA_DIR = ROOT_DIR / "DataConverter" / "GameData"
CSV_DIR = GAME_DATA_DIR / "Csv"
JSON_DIR = GAME_DATA_DIR / "Json"
BIN_DIR = GAME_DATA_DIR / "Bin"
CPP_OUT_DIR = ROOT_DIR / "Src" / "GeneratedFlatBuffers"
FLATC_PATH = ROOT_DIR / "vcpkg_installed" / "x64-windows" / "tools" / "flatbuffers" / "flatc.exe"

SCALAR_TYPES = {
    "bool",
    "byte",
    "ubyte",
    "short",
    "ushort",
    "int",
    "uint",
    "long",
    "ulong",
    "float",
    "double",
    "string",
}

def strip_comments(text: str) -> str:
    text = re.sub(r"//.*", "", text)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return text

def parse_schema(schema_path: Path) -> dict:
    text = strip_comments(schema_path.read_text(encoding="utf-8"))

    root_match = re.search(r"\broot_type\s+(\w+)\s*;", text)
    if not root_match:
        raise ValueError(f"{schema_path} has no root_type.")
    root_table_name = root_match.group(1)

    table_matches = re.finditer(r"\btable\s+(\w+)\s*\{(.*?)\}", text, flags=re.S)
    tables = {}
    for match in table_matches:
        table_name = match.group(1)
        body = match.group(2)
        fields = []
        field_matches = re.finditer(r"\b(\w+)\s*:\s*([A-Za-z_][\w]*|\[[A-Za-z_][\w]*\])", body)
        for field_match in field_matches:
            fields.append((field_match.group(1), field_match.group(2)))
        tables[table_name] = fields

    if root_table_name not in tables:
        raise ValueError(f"root_type {root_table_name} is not defined in {schema_path}")

    vector_fields = [
        (name, field_type[1:-1]) 
        for name, field_type in tables[root_table_name] 
        if field_type.startswith("[") and field_type.endswith("]")
    ]
    if len(vector_fields) != 1:
        raise ValueError(f"{root_table_name} must have exactly one vector field.")

    root_vector_name, row_table_name = vector_fields[0]
    if row_table_name not in tables:
        raise ValueError(f"Vector table {row_table_name} is not defined in {schema_path}.")

    row_fields = [
        (name, field_type)
        for name, field_type in tables[row_table_name]
        if field_type in SCALAR_TYPES
    ]

    if(len(row_fields) != len(tables[row_table_name])):
        raise ValueError(f"{row_table_name} constains unsupported nested fields.")

    return {
        "root_vector_name": root_vector_name,
        "row_table_name": row_table_name,
        "row_fields": row_fields,
    }

def convert_value(value: str, field_type: str):
    value = value.strip()

    if field_type == "string":
        return value
    if field_type == "bool":
        lowered = value.lower()
        if lowered in {"true", "1", "yes", "y"}:
            return True
        if lowered in {"false", "0", "no", "n"}:
            return False
        raise ValueError(f"Invalid bool value: {value}")
    if field_type in {"float", "double"}:
        return float(value)
    if field_type in {"byte", "ubyte", "short", "ushort", "int", "uint", "long", "ulong"}:
        return int(value)

    raise ValueError(f"Unsupported type: {field_type}") 

def csv_to_flatbuffers_json(schema_path: Path) -> Path:
    schema = parse_schema(schema_path)
    csv_path = CSV_DIR / f"{schema_path.stem}.csv"
    json_path = JSON_DIR / f"{schema_path.stem}.json"

    if not csv_path.exists():
        raise FileNotFoundError(f"CSV not found: {csv_path}")

    rows = []
    expected_columns = [name for name, _ in schema["row_fields"]]
    with csv_path.open("r", encoding="utf-8-sig", newline="") as csv_file:
        reader = csv.DictReader(csv_file)
        missing_columns = [column for column in expected_columns if column not in (reader.fieldnames or [])]
        if missing_columns:
            raise ValueError(f"{csv_path} missing columns: {', '.join(missing_columns)}")

        for line_number, row in enumerate(reader, start=2):
            converted = {}
            for field_name, field_type in schema["row_fields"]:
                raw_value = row.get(field_name, "")
                if raw_value is None or raw_value.strip() == "":
                    raise ValueError(f"{csv_path}:{line_number} empty value for {field_name}")
                try:
                    converted[field_name] = convert_value(raw_value, field_type)
                except ValueError as exc:
                    raise ValueError(f"{csv_path}:{line_number} {field_name}: {exc}") from exc
            rows.append(converted)

    JSON_DIR.mkdir(parents=True, exist_ok=True)
    data = {schema["root_vector_name"]: rows}
    json_path.write_text(json.dumps(data, indent=2))
    return json_path

def run_flatc(schema_path: Path, json_path: Path) -> None:
    if not FLATC_PATH.exists():
        raise FileNotFoundError(f"flatc not found: {FLATC_PATH}")

    CPP_OUT_DIR.mkdir(parents=True, exist_ok=True)
    BIN_DIR.mkdir(parents=True, exist_ok=True)

    subprocess.run(
        [str(FLATC_PATH), "--cpp", "-o", str(CPP_OUT_DIR), str(schema_path)], 
        check=True
    )

    subprocess.run(
        [str(FLATC_PATH), "-b", "-o", str(BIN_DIR), str(schema_path), str(json_path)], 
        check=True
    )

def convert_schema(schema_path: Path) -> None:
    json_path = csv_to_flatbuffers_json(schema_path)
    run_flatc(schema_path, json_path)
    print(f"Converted {schema_path.name} -> {json_path.name}, {schema_path.stem}.bin")

def main() -> int:
    parser = argparse.ArgumentParser(description="convert game CSV files to FlatBuffers binaries.")
    parser.add_argument(
        "schemas",
        nargs="*",
        type=Path,
        help="Optional .fbs files. If omitted, all . fbs files in DataConverter/GameData are converted."
    )
    args = parser.parse_args()

    schema_paths = args.schemas or sorted(GAME_DATA_DIR.glob("*.fbs"))
    if not schema_paths:
        print(f"No schemas found in {GAME_DATA_DIR}", file=sys.stderr)
        return 1

    try:
        for schema_path in schema_paths:
            convert_schema(schema_path.resolve())
    except (FileNotFoundError, ValueError, subprocess.CalledProcessError) as exc:
        print(f"Data conversion failed: {exc}", file=sys.stderr)
        return 1

    return 0

if __name__ == "__main__":
    raise SystemExit(main())

