# PocketOps

**A pocket-sized, modular DevOps terminal powered by M5Stack Cardputer ADV.**

PocketOps is an open-source embedded platform designed for infrastructure monitoring, remote server management, and hardware diagnostics.

The project aims to turn the M5Stack Cardputer ADV into a practical, extensible engineering multitool rather than a single-purpose device.

## Project Goals

- Provide quick access to infrastructure status without a laptop.
- Execute predefined server maintenance operations.
- Monitor application deployments and background jobs.
- Deliver visual and audible infrastructure alerts.
- Support external hardware modules and diagnostic tools.
- Maintain a lightweight, responsive, keyboard-driven interface.
- Operate independently of third-party cloud services.

## Hardware

| Component | Specification |
|---|---|
| Device | M5Stack Cardputer ADV (K132-ADV) |
| MCU | ESP32-S3 |
| CPU | Dual-core, up to 240 MHz |
| SRAM | 512 KB |
| Flash | 8 MB |
| Display | 240 × 135 IPS LCD |
| Connectivity | Wi-Fi, Bluetooth LE |
| Input | Integrated keyboard |
| Storage | microSD |
| Expansion | Grove, Cap-Bus, USB Type-C |

## Architecture

PocketOps consists of three main components:

### Firmware

A modular embedded application platform running on the ESP32-S3.

- C++ and Arduino Framework
- FreeRTOS task scheduling
- M5Cardputer and M5GFX
- Application launcher
- Event-driven architecture
- Asynchronous network operations
- Local configuration storage
- Hardware abstraction layer

### Backend

A self-hosted infrastructure management API.

- Laravel 13
- PHP 8.4+
- Redis
- Laravel Horizon
- REST API
- SSH-based server management
- Background command execution
- Authentication and audit logging

### Web Client

A lightweight mobile-friendly web interface providing access to the same infrastructure management API.

## Planned Features

### Infrastructure Monitoring

- Server availability
- CPU and memory utilization
- Disk usage
- System uptime
- Application status
- Deployment status
- Visual and audible alerts

### Remote Operations

- Application redeployment
- Docker service management
- Laravel database migrations
- Laravel Horizon restart
- Server reboot
- Custom predefined maintenance actions
- Command execution history

### Integrations

- Dokploy
- Coolify
- Docker
- Linux servers
- Laravel applications

### Hardware Extensions

- External ADC modules
- Basic voltage measurements
- Signal visualization
- Environmental sensors
- I²C, SPI and UART peripherals
- Custom expansion boards

## Security Principles

PocketOps is designed around controlled remote operations rather than unrestricted remote shell access.

- HTTPS communication
- Device authentication
- Server-side action authorization
- Predefined and validated commands
- Dedicated SSH credentials
- SSH host key verification
- Least-privilege access
- Confirmation for destructive operations
- Execution audit logs

SSH credentials are managed by the backend and are not stored on the Cardputer.

## Repository Structure

```
PocketOps/
├── firmware/       # ESP32-S3 firmware
├── backend/        # Laravel management API
├── web/            # Web client
├── hardware/       # Expansion modules and schematics
├── docs/           # Technical documentation
└── README.md
```

## Development Environment

- Linux
- Visual Studio Code
- PlatformIO
- Arduino Framework
- Espressif ESP32 toolchain
- Docker
- Composer

## Roadmap

### Phase 0 — Hardware Bring-up

- [x] Initial hardware inspection
- [x] USB Serial/JTAG connection
- [x] Linux device permissions
- [x] ESP32-S3 identification
- [x] Factory firmware backup
- [ ] PlatformIO project configuration
- [ ] First custom firmware

### Phase 1 — Firmware Foundation

- [ ] Hardware abstraction layer
- [ ] Display rendering
- [ ] Keyboard input handling
- [ ] System information application
- [ ] Application launcher
- [ ] FreeRTOS task architecture
- [ ] Event queue
- [ ] Configuration storage

### Phase 2 — Connectivity

- [ ] Wi-Fi connection manager
- [ ] HTTPS client
- [ ] JSON serialization
- [ ] Device authentication
- [ ] Connection recovery
- [ ] Backend API foundation

### Phase 3 — DevOps Toolkit

- [ ] Server monitoring
- [ ] Remote action execution
- [ ] Dokploy integration
- [ ] Coolify integration
- [ ] Execution history
- [ ] Infrastructure alerts

### Phase 4 — Hardware Toolkit

- [ ] External module interface
- [ ] ADC integration
- [ ] Voltmeter application
- [ ] Basic signal visualization
- [ ] Custom expansion board prototypes

### Phase 5 — Platform Improvements

- [ ] OTA firmware updates
- [ ] Power management
- [ ] Mobile web client
- [ ] Application lifecycle management
- [ ] Developer documentation

## Project Status

**Early development — hardware bring-up.**

PocketOps is currently under active development. Architecture, interfaces and planned features are subject to change.

The project is not yet ready for production use.

## Design Philosophy

- Reliability over unnecessary complexity.
- Functionality over decoration.
- Modularity over monolithic firmware.
- Predictable behavior over clever abstractions.
- Self-hosted infrastructure over mandatory cloud dependencies.

## License

To be determined.

---

**PocketOps — Infrastructure in your pocket.**
