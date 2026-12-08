const express = require('express');
const router = express.Router();
const cardController = require('../controllers/cardController');
const authMiddleware = require('../middleware/auth');


router.post('/', cardController.createCard);
router.post('/check-card-validity', cardController.checkCardValidity);
router.get('/get-card-info', authMiddleware, cardController.getCardInfoByTokens);
router.post('/deactivate-card', cardController.deactivateCard);

module.exports = router;