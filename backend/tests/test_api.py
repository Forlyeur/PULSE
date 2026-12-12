
from fastapi.testclient import TestClient

from backend.app.main import app


client = TestClient(app)


def sample_snapshot():
    return {
        "hostname": "PULSE-PC",
        "timestamp": 1000,
        "cpu_usage": 75.5,
        "memory": {
            "usage_percent": 65.0,
            "total_bytes": 16000000000,
            "available_bytes": 5600000000,
            "used_bytes": 10400000000,
        },
        "disks": [],
        "networks": [],
        "processes": [],
    }


def test_root_endpoint():
    response = client.get("/")

    assert response.status_code == 200
    assert response.json()["message"] == "PULSE API is running"


def test_health_endpoint():
    response = client.get("/health")

    assert response.status_code == 200
    assert response.json()["status"] == "healthy"


def test_receive_valid_metrics():
    response = client.post(
        "/api/v1/metrics",
        json=sample_snapshot(),
    )

    assert response.status_code == 200

    data = response.json()

    assert data["status"] == "success"
    assert data["hostname"] == "PULSE-PC"
    assert data["timestamp"] == 1000


def test_reject_invalid_cpu_usage():
    snapshot = sample_snapshot()
    snapshot["cpu_usage"] = 150.0

    response = client.post(
        "/api/v1/metrics",
        json=snapshot,
    )

    assert response.status_code == 422


def test_reject_missing_hostname():
    snapshot = sample_snapshot()
    del snapshot["hostname"]

    response = client.post(
        "/api/v1/metrics",
        json=snapshot,
    )

    assert response.status_code == 422
