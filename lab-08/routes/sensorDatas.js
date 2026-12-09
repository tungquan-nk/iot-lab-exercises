const express = require("express");
const SensorData = require("../models/SensorData");
const createCrudHandlers = require("./crudRouter");

const router = express.Router();
const handlers = createCrudHandlers(SensorData, "SensorData");

/**
 * @swagger
 * components:
 *   schemas:
 *     SensorData:
 *       type: object
 *       required:
 *         - SensorName
 *         - SensorValue
 *       properties:
 *         _id:
 *           type: string
 *           description: Auto-generated MongoDB ID
 *         SensorName:
 *           type: string
 *           example: Temp
 *         SensorValue:
 *           type: number
 *           example: 30
 */

/**
 * @swagger
 * /api/SensorDatas:
 *   get:
 *     summary: Get all sensor data records
 *     tags: [SensorDatas]
 *     responses:
 *       200:
 *         description: List of sensor data
 *         content:
 *           application/json:
 *             schema:
 *               type: array
 *               items:
 *                 $ref: '#/components/schemas/SensorData'
 */
router.get("/", handlers.getAll);

/**
 * @swagger
 * /api/SensorDatas:
 *   post:
 *     summary: Create a new sensor data record
 *     tags: [SensorDatas]
 *     requestBody:
 *       required: true
 *       content:
 *         application/json:
 *           schema:
 *             $ref: '#/components/schemas/SensorData'
 *     responses:
 *       201:
 *         description: Created sensor data
 *       400:
 *         description: Invalid input
 */
router.post("/", handlers.create);

/**
 * @swagger
 * /api/SensorDatas/{id}:
 *   get:
 *     summary: Get sensor data by ID
 *     tags: [SensorDatas]
 *     parameters:
 *       - in: path
 *         name: id
 *         required: true
 *         schema:
 *           type: string
 *     responses:
 *       200:
 *         description: Sensor data found
 *       404:
 *         description: Sensor data not found
 */
router.get("/:id", handlers.getById);

/**
 * @swagger
 * /api/SensorDatas/{id}:
 *   put:
 *     summary: Update sensor data by ID
 *     tags: [SensorDatas]
 *     parameters:
 *       - in: path
 *         name: id
 *         required: true
 *         schema:
 *           type: string
 *     requestBody:
 *       required: true
 *       content:
 *         application/json:
 *           schema:
 *             $ref: '#/components/schemas/SensorData'
 *     responses:
 *       200:
 *         description: Updated sensor data
 *       404:
 *         description: Sensor data not found
 */
router.put("/:id", handlers.update);

/**
 * @swagger
 * /api/SensorDatas/{id}:
 *   delete:
 *     summary: Delete sensor data by ID
 *     tags: [SensorDatas]
 *     parameters:
 *       - in: path
 *         name: id
 *         required: true
 *         schema:
 *           type: string
 *     responses:
 *       200:
 *         description: Deleted sensor data
 *       404:
 *         description: Sensor data not found
 */
router.delete("/:id", handlers.remove);

module.exports = router;
