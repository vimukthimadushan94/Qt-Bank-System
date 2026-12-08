const express = require('express');
const router = express.Router();
const accountController = require('../controllers/accountController');
const authMiddleware = require('../middleware/auth');

router.post('/', accountController.createAccount);
router.delete('/:id', accountController.deleteAccount);
router.get('/get-own-account/:account_type', authMiddleware, accountController.getOwnAccount);
router.get('/all',authMiddleware, accountController.getAllAccounts);

module.exports = router;
