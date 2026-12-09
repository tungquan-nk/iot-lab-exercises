require("dotenv").config();
const express = require("express");
const mongoose = require("mongoose");
const cors = require("cors");
const swaggerUi = require("swagger-ui-express");
const swaggerJsdoc = require("swagger-jsdoc");

const sensorDatasRouter = require("./routes/sensorDatas");
const usersRouter = require("./routes/users");

const app = express();
const PORT = process.env.PORT || 3000;
const MONGODB_URI = process.env.MONGODB_URI;

app.use(cors());
app.use(express.json());

// Swagger UI configuration
const swaggerOptions = {
    definition: {
        openapi: "3.0.0",
        info: {
            title: "IoT Lab 08 - Web API",
            version: "1.0.0",
            description: "REST API for SensorDatas and Users (Node.js + Express + MongoDB)"
        },
        servers: [
            {
                url: `http://localhost:${PORT}`
            }
        ]
    },
    apis: ["./routes/*.js"]
};

const swaggerSpec = swaggerJsdoc(swaggerOptions);
app.use("/swagger", swaggerUi.serve, swaggerUi.setup(swaggerSpec));

// Redirect root to Swagger UI
app.get("/", (_req, res) => {
    res.redirect("/swagger");
});

// API routes
app.use("/api/SensorDatas", sensorDatasRouter);
app.use("/api/Users", usersRouter);

// Connect to MongoDB and start server
if (!MONGODB_URI) {
    console.warn("Thiếu MONGDB_URI");
}

mongoose
    .connect(MONGODB_URI)
    .then(() => {
        console.log("Connected to MongoDB");
        app.listen(PORT, () => {
            console.log(`Server running at http://localhost:${PORT}`);
            console.log(`Swagger UI available at http://localhost:${PORT}/swagger`);
        });
    })
    .catch((err) => {
        console.error("MongoDB connection error:", err.message);
        process.exit(1);
    });
