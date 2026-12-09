const mongoose = require("mongoose");

const sensorDataSchema = new mongoose.Schema(
    {
        SensorName: {
            type: String,
            required: true
        },
        SensorValue: {
            type: Number,
            required: true
        }
    }
);

module.exports = mongoose.model("SensorData", sensorDataSchema);