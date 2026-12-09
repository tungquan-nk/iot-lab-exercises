const express = require("express");
const User = require("../models/User");
const createCrudHandlers = require("./crudRouter");

const router = express.Router();
const handlers = createCrudHandlers(User, "User");

/**
 * @swagger
 * components:
 *   schemas:
 *     User:
 *       type: object
 *       required:
 *         - UserName
 *         - Password
 *         - Email
 *       properties:
 *         _id:
 *           type: string
 *           description: Auto-generated MongoDB ID
 *         UserName:
 *           type: string
 *           example: student01
 *         Password:
 *           type: string
 *           example: "123456"
 *         Email:
 *           type: string
 *           example: student01@hust.edu.vn
 */

/**
 * @swagger
 * /api/Users:
 *   get:
 *     summary: Get all users
 *     tags: [Users]
 *     responses:
 *       200:
 *         description: List of users
 *         content:
 *           application/json:
 *             schema:
 *               type: array
 *               items:
 *                 $ref: '#/components/schemas/User'
 */
router.get("/", handlers.getAll);

/**
 * @swagger
 * /api/Users:
 *   post:
 *     summary: Create a new user
 *     tags: [Users]
 *     requestBody:
 *       required: true
 *       content:
 *         application/json:
 *           schema:
 *             $ref: '#/components/schemas/User'
 *     responses:
 *       201:
 *         description: Created user
 *       400:
 *         description: Invalid input
 */
router.post("/", handlers.create);

/**
 * @swagger
 * /api/Users/{id}:
 *   get:
 *     summary: Get user by ID
 *     tags: [Users]
 *     parameters:
 *       - in: path
 *         name: id
 *         required: true
 *         schema:
 *           type: string
 *     responses:
 *       200:
 *         description: User found
 *       404:
 *         description: User not found
 */
router.get("/:id", handlers.getById);

/**
 * @swagger
 * /api/Users/{id}:
 *   put:
 *     summary: Update user by ID
 *     tags: [Users]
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
 *             $ref: '#/components/schemas/User'
 *     responses:
 *       200:
 *         description: Updated user
 *       404:
 *         description: User not found
 */
router.put("/:id", handlers.update);

/**
 * @swagger
 * /api/Users/{id}:
 *   delete:
 *     summary: Delete user by ID
 *     tags: [Users]
 *     parameters:
 *       - in: path
 *         name: id
 *         required: true
 *         schema:
 *           type: string
 *     responses:
 *       200:
 *         description: Deleted user
 *       404:
 *         description: User not found
 */
router.delete("/:id", handlers.remove);

module.exports = router;
