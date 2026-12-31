const express = require("express");
const http = require("http");
const { Server } = require("socket.io");
const mqtt = require("mqtt");

// =================================
// WEB SERVER
// =================================

const app = express();
const server = http.createServer(app);
const io = new Server(server);

app.use(express.static("public"));

server.listen(3000, "0.0.0.0", () => {
    console.log("--------------------------------");
    console.log(" BIO REACTOR SCADA");
    console.log("--------------------------------");
    console.log("LOCAL: http://localhost:3000");
});

// =================================
// MQTT HIVEMQ
// =================================

const MQTT_URL =
    "mqtts://dc33ca377c5a4e7cb12e9d42a8ca7961.s1.eu.hivemq.cloud:8883";

const mqttClient = mqtt.connect(MQTT_URL, {
    username: process.env.MQTT_USER,
    password: process.env.MQTT_PASS,
    rejectUnauthorized: true,

    clientId: "SCADA_LAPTOP_" + Math.random().toString(16).slice(2),

    reconnectPeriod: 3000,
    connectTimeout: 10000
});

// =================================
// CONNECTION
// =================================

mqttClient.on("connect", () => {

    console.log("[MQTT] CONNECTED");

    mqttClient.subscribe("bioreactor/data", (error) => {

        if (error) {
            console.log("[MQTT] SUBSCRIBE ERROR:", error.message);
        } else {
            console.log("[MQTT] SUBSCRIBED: bioreactor/data");
        }

    });

});

mqttClient.on("reconnect", () => {
    console.log("[MQTT] RECONNECTING...");
});

mqttClient.on("error", (error) => {
    console.log("[MQTT] ERROR:", error.message);
});

mqttClient.on("offline", () => {
    console.log("[MQTT] OFFLINE");
});

// =================================
// DATA PROCESSING
// =================================

mqttClient.on("message", (topic, message) => {

    if (topic !== "bioreactor/data") return;
    const raw = message.toString();

    console.log("\n========== MQTT DEBUG ==========");
    console.log("TOPIC:", topic);
    console.log("LENGTH:", message.length);
    console.log("RAW:", JSON.stringify(raw));
    console.log("HEX:", message.toString("hex"));
    console.log("================================");

    const values = raw.split(",").map(Number);

    if (values.length !== 8 || values.some(value => !Number.isFinite(value))) {

        console.log("[DATA ERROR] Invalid CSV");
        return;

    }

    const data = {

        air: values[0],
        hum: values[1],
        water: values[2],
        turb: values[3],
        pm25: values[4],
        pm10: values[5],
        co2: values[6],
        light: values[7],

        timestamp: Date.now()

    };

    console.log("[SCADA DATA]", data);

    io.emit("scada", data);

});

// =================================
// SOCKET.IO
// =================================

io.on("connection", (socket) => {

    console.log("[WEB] CLIENT CONNECTED:", socket.id);

    socket.on("disconnect", () => {
        console.log("[WEB] CLIENT DISCONNECTED:", socket.id);
    });

});