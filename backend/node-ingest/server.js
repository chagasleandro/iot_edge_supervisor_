const mqtt = require('mqtt');
const Influx = require('influx');

const MQTT_URL = process.env.MQTT_URL || 'mqtt://localhost:1883';
const INFLUX_HOST = process.env.INFLUX_HOST || 'localhost';
const INFLUX_DB = process.env.INFLUX_DB || 'iot_metrics';

const client = mqtt.connect(MQTT_URL, { reconnectPeriod: 2000 });

const influx = new Influx.InfluxDB({
  host: INFLUX_HOST,
  database: INFLUX_DB,
  schema: [
    {
      measurement: 'sensor_readings',
      fields: { temp: Influx.FieldType.FLOAT, hum: Influx.FieldType.FLOAT, vib_rms: Influx.FieldType.FLOAT, anomaly: Influx.FieldType.INTEGER },
      tags: [ 'device' ]
    }
  ]
});

influx.getDatabaseNames()
  .then(names => {
    if (!names.includes(INFLUX_DB)) {
      return influx.createDatabase(INFLUX_DB);
    }
  })
  .catch(err => console.error('Error creating InfluxDB database!', err));

client.on('connect', () => {
  console.log('MQTT connected');
  client.subscribe('devices/+/telemetry', { qos: 1 });
});

client.on('message', (topic, message) => {
  try {
    const payload = JSON.parse(message.toString());
    const device = payload.device_id || 'unknown';
    const ts = payload.ts ? new Date(payload.ts * 1000) : new Date();
    const sensors = payload.sensors || {};
    const anomaly = payload.anomaly ? 1 : 0;

    influx.writePoints([{
      measurement: 'sensor_readings',
      tags: { device },
      fields: Object.assign({}, sensors, { anomaly }),
      timestamp: ts
    }]).catch(err => console.error('influx write error', err));

  } catch (err) {
    console.error('failed to parse message', err);
  }
});

client.on('error', (err) => {
  console.error('MQTT error', err);
});

console.log('node-ingest running');
