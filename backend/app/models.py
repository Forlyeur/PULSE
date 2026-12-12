
from typing import Optional

from pydantic import BaseModel, Field


class MemoryMetrics(BaseModel):
    usage_percent: float = Field(ge=0, le=100)
    total_bytes: int = Field(ge=0)
    available_bytes: int = Field(ge=0)
    used_bytes: int = Field(ge=0)


class DiskMetrics(BaseModel):
    drive_name: str
    usage_percent: float = Field(ge=0, le=100)
    total_bytes: int = Field(ge=0)
    available_bytes: int = Field(ge=0)
    used_bytes: int = Field(ge=0)


class NetworkMetrics(BaseModel):
    interface_name: str
    bytes_received: int = Field(ge=0)
    bytes_sent: int = Field(ge=0)
    download_mbps: float = Field(ge=0)
    upload_mbps: float = Field(ge=0)


class ProcessMetrics(BaseModel):
    process_id: int = Field(ge=0)
    process_name: str
    memory_bytes: int = Field(ge=0)
    cpu_usage_percent: float = Field(ge=0, le=100)


class MetricSnapshot(BaseModel):
    hostname: str
    timestamp: int

    cpu_usage: Optional[float] = Field(default=None, ge=0, le=100)

    memory: Optional[MemoryMetrics] = None
    disks: Optional[list[DiskMetrics]] = None
    networks: Optional[list[NetworkMetrics]] = None
    processes: Optional[list[ProcessMetrics]] = None
