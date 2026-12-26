import subprocess
import time
from pathlib import Path

project_root = Path(__file__).parent.parent

integration_executable = (
    project_root / "build" / "test_can_integration"
)

def test_can_integration():
    process = subprocess.Popen(
        [str(integration_executable)],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True
    )

    try:
        time.sleep(1)

        send_frame = subprocess.run(
            ["cansend", "vcan0", "123#09C400018BCD1388"],
            capture_output=True,
            text=True,
            timeout=5
        )

        assert send_frame.returncode == 0, send_frame.stderr

        stdout, stderr = process.communicate(timeout=10)

        assert process.returncode == 0, stderr
        assert "[PASS] Valid frame accepted" in stdout
        assert "[PASS] Temperature within valid range" in stdout
        assert "[PASS] Pressure within valid range" in stdout
        assert "[PASS] Humidity within valid range" in stdout
        assert "Integration Test Passed" in stdout

    finally:
        if process.poll() is None:
            process.terminate()
            process.wait(timeout=5)

