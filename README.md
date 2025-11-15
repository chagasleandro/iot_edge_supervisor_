# IoT Edge Supervisor

ESP32 rodando **RIOT OS** com multitarefa, TinyML (anomaly detection), OTA updates, CoAP/CBOR e MQTT. Telemetria para InfluxDB + Grafana e arquitetura pronta para escala.

## Recursos

- Firmware em RIOT OS (C) com módulos: Sensor Manager, Edge AI, Network Manager, OTA, Watchdog.
- Protocolos profissionais: MQTT (QoS1), CoAP, payloads CBOR.
- TinyML para inferência local (TensorFlow Lite Micro).
- Backend: MQTT Broker (Eclipse Mosquitto), Node.js para ingestão, InfluxDB, Grafana.
- Docker Compose para deploy local do ambiente de backend.
- README, Diagrama de arquitetura, exemplos de payload e instruções para LinkedIn.

## Estrutura

/iot-edge-supervisor/
 <br/>├── firmware/            # Código RIOT OS
 <br/>│   ├── src/
 <br/>│   │   ├── main.c
 <br/>│   │   ├── sensors.c
 <br/>│   │   ├── edge_ai.c
 <br/>│   │   ├── network.c
 <br/>│   │   └── ota.c
 <br/>│   └── Makefile         # build RIOT app
 <br/>├── backend/
 <br/>│   ├── docker-compose.yml
 <br/>│   ├── node-ingest/
 <br/>│   │   └── server.js
 <br/>│   └── mosquitto/
 <br/>├── docs/
 <br/>│   ├── arquitetura.png  # arquivo da imagem (gerar separado)
 <br/>│   └── payloads.md
 <br/>└── README.md

## Quick Start (local)

1. **Backend (Docker)**

```bash
# na pasta backend/
docker compose up -d
```

2. **Firmware (RIOT OS)**

- Instale RIOT OS conforme a documentação oficial: https://doc.riot-os.org/
- Clone o repositório e rode:

```bash
# dentro de firmware/
make BOARD=esp32-wrover module_name=
```

3. **Provisionamento e teste**

- Configure `config.h` com MQTT broker (endereço), device_id e tópicos.
- Faça flash via `make BOARD=esp32-wrover flash`.

## Payloads (exemplos)

**CBOR compact (exemplo em pseudo-hex)**

```
{ device_id: "esp32-01", ts: 1690000000, sensors: { temp: 25.3, hum: 58, vib_rms: 0.012 } }
```

**MQTT JSON**

```json
{
  "device_id": "esp32-01",
  "ts": 1690000000,
  "sensors": {
    "temp": 25.3,
    "hum": 58,
    "vib_rms": 0.012
  },
  "anomaly": false
}
```

## Contribuição

- Abra issues para bugs e melhoria.
- Pull requests com código testado são bem-vindos.

## Licença

MIT
