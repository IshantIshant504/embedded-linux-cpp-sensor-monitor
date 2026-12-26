import sys
from pathlib import Path

import pytest

project_root = Path(__file__).parent.parent
sys.path.insert(0, str(project_root / "python_src"))

from sensor_csv import read_sensor_csv, validate_sensor_rows


# Existing CSV file
file_path = project_root / "data" / "sensor_log.csv"


def test_read_sensor_csv():
    rows = read_sensor_csv(file_path)

    assert len(rows) > 0
    assert "Timestamp" in rows[0]
    assert "Temperature_C" in rows[0]
    assert "Pressure_hPa" in rows[0]
    assert "Humidity_RH%" in rows[0]


def test_validate_sensor_rows():
    rows = read_sensor_csv(file_path)

    faults = validate_sensor_rows(rows)

    assert faults == [], "\n".join(faults)


def test_missing_csv_file():
    missing_file = project_root / "data" / "missing.csv"

    with pytest.raises(FileNotFoundError):
        read_sensor_csv(missing_file)


def test_path_is_directory():
    with pytest.raises(ValueError):
        read_sensor_csv(project_root / "data")


