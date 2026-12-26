import csv
from pathlib import Path

def read_sensor_csv(file_path):
    file_path = Path(file_path)

    if not file_path.exists():
        raise FileNotFoundError(f"CSV file not found: {file_path}")

    if not file_path.is_file():
        raise ValueError(f"Path is not a file: {file_path}")

    with open(file_path, "r", newline="") as file:
        reader = csv.DictReader(file)
        rows = list(reader)

    return rows

def validate_sensor_rows(rows):
    faults = []

    for row_number, row in enumerate(rows, start=2):

        timestamp = row["Timestamp"]

        try:
            temp = float(row["Temperature_C"])
            press = float(row["Pressure_hPa"])
            humi = float(row["Humidity_RH%"])

        except (ValueError, TypeError) as error:
            message = (
                f"[FAIL] Row {row_number} | {timestamp} | "
                f"Invalid numeric sensor data: {error}"
            )
            faults.append(message)
            continue

        if not (-40.0 <= temp <= 85.0):
            message = (
                f"[FAIL] Row {row_number} | {timestamp} | "
                f"Temperature: {temp} C (Expected: -40 to 85 C)"
            )
            faults.append(message)

        if not (300.0 <= press <= 1100.0):
            message = (
                f"[FAIL] Row {row_number} | {timestamp} | "
                f"Pressure: {press} hPa (Expected: 300 to 1100 hPa)"
            )
            faults.append(message)

        if not (0.0 <= humi <= 100.0):
            message = (
                f"[FAIL] Row {row_number} | {timestamp} | "
                f"Humidity: {humi}% (Expected: 0 to 100%)"
            )
            faults.append(message)

    return faults

