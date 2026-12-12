# PULSE — Project Specification

## 1. Overview

PULSE is a self-hosted system monitoring and observability platform designed to collect, process, store, and visualize performance metrics from multiple computers.

The goal is to build a scalable, modular, and reliable monitoring system while exploring systems programming, backend development, and frontend engineering.

## 2. Objectives

- Monitor computer hardware and system performance.
- Collect metrics from multiple computers.
- Display real-time and historical system data.
- Detect unusual resource usage through configurable alerts.
- Build a maintainable and modular architecture.
- Support Windows and Linux.

## 3. Technology Stack

| Component | Technology |
|---|---|
| Monitoring Agent | C++20 |
| Backend API | Python, FastAPI |
| Database | PostgreSQL |
| Frontend | React, TypeScript |
| Build System | CMake |
| Deployment | Docker |
| Testing | Pytest, C++ tests |
| CI/CD | GitHub Actions |

## 4. Architecture

PULSE consists of three primary components:

### Monitoring Agent
A native C++ application installed on monitored computers.

Responsibilities:
- Collect CPU usage.
- Collect memory utilization.
- Collect disk statistics.
- Collect network statistics.
- Collect process information.
- Send metrics to the backend.

Platform-specific collection code will be separated to support Windows and Linux.

### Backend
A Python FastAPI application.

Responsibilities:
- Receive metrics from agents.
- Validate incoming data.
- Process and store metrics.
- Provide REST API endpoints.
- Manage monitoring devices and alerts.

### Frontend
A React and TypeScript dashboard.

Responsibilities:
- Display live system metrics.
- Visualize historical data.
- Show monitored computers.
- Display alerts and system status.

## 5. Initial Platform Support

- Windows: First implementation target.
- Linux: Planned subsequent implementation.

The architecture should avoid unnecessary operating-system dependencies outside the agent's platform-specific collection layer.

## 6. Development Roadmap

1. Project setup and architecture.
2. C++ monitoring agent.
3. Backend REST API.
4. Database integration.
5. Live monitoring dashboard.
6. Multi-machine support.
7. Alerts and historical analytics.
8. Docker deployment.
9. Automated testing and CI/CD.
10. Documentation and public release.

## 7. Development Principles

- Keep components modular and maintainable.
- Prefer readable, well-documented code.
- Use Git for version control.
- Write tests for important functionality.
- Avoid unnecessary dependencies.
- Document significant architectural decisions.
- Prioritize correctness and reliability over premature optimization.

## 8. Project Status

Current phase: Initial project setup.

No monitoring functionality has been implemented yet.