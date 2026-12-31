const socket = io();

// =================================
// ELEMENTS
// =================================

const elements = {

    air: document.getElementById("air"),
    hum: document.getElementById("hum"),
    water: document.getElementById("water"),
    co2: document.getElementById("co2"),
    pm25: document.getElementById("pm25"),
    pm10: document.getElementById("pm10"),
    turb: document.getElementById("turb")

};

// =================================
// CHART DATA
// =================================

const MAX_HISTORY = 5600;

let labels = [];

let tempData = [];
let co2Data = [];
let pmData = [];

// =================================
// CHART CONFIGURATION
// =================================

function createChart(id, label, color, data) {

    return new Chart(
        document.getElementById(id),
        {

            type: "line",

            data: {

                labels: labels,

                datasets: [{

                    label: label,
                    data: data,

                    borderColor: color,
                    borderWidth: 3,

                    pointRadius: 0,
                    tension: 0.4

                }]

            },

            options: {

                responsive: true,
                maintainAspectRatio: false,
                animation: false,

                interaction: {
                    intersect: false,
                    mode: "index"
                },

                plugins: {

                    legend: {

                        labels: {
                            color: "white"
                        }

                    }

                },

                scales: {

                    x: {

                        ticks: {
                            color: "#aaa",
                            maxTicksLimit: 10
                        },

                        grid: {
                            color: "rgba(255,255,255,0.05)"
                        }

                    },

                    y: {

                        ticks: {
                            color: "#aaa"
                        },

                        grid: {
                            color: "rgba(255,255,255,0.05)"
                        }

                    }

                }

            }

        }

    );

}

// =================================
// CREATE CHARTS
// =================================

const tempChart = createChart(
    "tempChart",
    "Температура воздуха °C",
    "#00ff88",
    tempData
);

const co2Chart = createChart(
    "co2Chart",
    "CO₂ ppm",
    "#ffee00",
    co2Data
);

const airChart = createChart(
    "airChart",
    "PM2.5 мкг/м³",
    "#bb00ff",
    pmData
);

// =================================
// TIME
// =================================

function getTime() {

    return new Date().toLocaleTimeString("ru-RU");

}

// =================================
// UPDATE CARDS
// =================================

function updateCards(data) {

    elements.air.textContent =
        data.air.toFixed(1) + " °C";

    elements.hum.textContent =
        data.hum.toFixed(1) + " %";

    elements.water.textContent =
        data.water.toFixed(2) + " °C";

    elements.co2.textContent =
        data.co2 + " ppm";

    elements.pm25.textContent =
        data.pm25;

    elements.pm10.textContent =
        data.pm10;

    elements.turb.textContent =
        data.turb;

}

// =================================
// UPDATE HISTORY
// =================================

function updateHistory(data) {

    labels.push(getTime());

    tempData.push(data.air);
    co2Data.push(data.co2);
    pmData.push(data.pm25);

    if (labels.length > MAX_HISTORY) {

        labels.shift();

        tempData.shift();
        co2Data.shift();
        pmData.shift();

    }

}

// =================================
// MQTT DATA
// =================================

socket.on("scada", (data) => {

    console.log("[SCADA]", data);

    updateCards(data);

    updateHistory(data);

    tempChart.update("none");
    co2Chart.update("none");
    airChart.update("none");

});

// =================================
// CONNECTION STATUS
// =================================

socket.on("connect", () => {

    console.log("[SOCKET] CONNECTED");

});

socket.on("disconnect", () => {

    console.log("[SOCKET] DISCONNECTED");

});