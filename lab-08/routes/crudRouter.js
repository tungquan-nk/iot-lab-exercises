const mongoose = require("mongoose");

/**
 * @param {mongoose.Model} Model
 * @param {string} resourceName
 */
function createCrudHandlers(Model, resourceName) {
    const isValidId = (id) => mongoose.Types.ObjectId.isValid(id);

    return {
        getAll: async (_req, res) => {
            try {
                const items = await Model.find();
                res.status(200).json(items);
            } catch (err) {
                res.status(500).json({ message: err.message });
            }
        },

        getById: async (req, res) => {
            if (!isValidId(req.params.id)) {
                return res.status(400).json({ message: `Invalid ${resourceName} id` });
            }
            try {
                const item = await Model.findById(req.params.id);
                if (!item) {
                    return res.status(404).json({ message: `${resourceName} not found` });
                }
                res.status(200).json(item);
            } catch (err) {
                res.status(500).json({ message: err.message });
            }
        },

        create: async (req, res) => {
            try {
                const created = await Model.create(req.body);
                res.status(201).json(created);
            } catch (err) {
                res.status(400).json({ message: err.message });
            }
        },

        update: async (req, res) => {
            if (!isValidId(req.params.id)) {
                return res.status(400).json({ message: `Invalid ${resourceName} id` });
            }
            try {
                const updated = await Model.findByIdAndUpdate(
                    req.params.id,
                    req.body,
                    { new: true, runValidators: true }
                );
                if (!updated) {
                    return res.status(404).json({ message: `${resourceName} not found` });
                }
                res.status(200).json(updated);
            } catch (err) {
                res.status(400).json({ message: err.message });
            }
        },

        remove: async (req, res) => {
            if (!isValidId(req.params.id)) {
                return res.status(400).json({ message: `Invalid ${resourceName} id` });
            }
            try {
                const deleted = await Model.findByIdAndDelete(req.params.id);
                if (!deleted) {
                    return res.status(404).json({ message: `${resourceName} not found` });
                }
                res.status(200).json(deleted);
            } catch (err) {
                res.status(500).json({ message: err.message });
            }
        }
    };
}

module.exports = createCrudHandlers;
