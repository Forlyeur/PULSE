
from fastapi import FastAPI, HTTPException

from backend.app.models import MetricSnapshot

app = FastAPI(
    title="PULSE API",
    description="Backend API for the PULSE monitoring platform",
    version="0.1.0",
)


@app.get("/")
def root():
    return {
        "message": "PULSE API is running",
        "version": "0.1.0",
    }


@app.get("/health")
def health_check():
    return {
        "status": "healthy",
    }


@app.post("/api/v1/metrics")
def receive_metrics(snapshot: MetricSnapshot):
    return {
        "status": "success",
        "message": "Metric snapshot received",
        "hostname": snapshot.hostname,
        "timestamp": snapshot.timestamp,
    }
