const express = require("express");
const cors = require("cors");
require("dotenv").config();
const Anthropic = require("@anthropic-ai/sdk");

const app = express();
app.use(cors());
app.use(express.json());

const client = new Anthropic({ 
  apiKey: process.env.ANTHROPIC_API_KEY 
});

// Test route
app.get("/", (req, res) => {
  res.send("Cure AI backend is running!");
});

// AI Symptom Checker
app.post("/chat", async (req, res) => {
  try {
    const { message } = req.body;
    const response = await client.messages.create({
      model: "claude-opus-4-5",
      max_tokens: 1024,
      system: "You are Cure AI, a friendly medical assistant. Help users understand their symptoms. Always remind them to see a real doctor.",
      messages: [{ role: "user", content: message }],
    });
    res.json({ reply: response.content[0].text });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

// Book Appointment
app.post("/appointments/book", async (req, res) => {
  try {
    const { name, doctor, specialty, date, time, notes } = req.body;
    res.json({ message: "Appointment booked!", data: req.body });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

// Get Appointments
app.get("/appointments", async (req, res) => {
  res.json({ appointments: [] });
});

// Save Health Record
app.post("/health-records/save", async (req, res) => {
  try {
    res.json({ message: "Health record saved!", data: req.body });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

const PORT = 5000;
app.listen(PORT, () => {
  console.log(`✅ Cure AI backend running on port ${PORT}`);
});