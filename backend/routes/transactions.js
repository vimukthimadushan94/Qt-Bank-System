const express = require('express');
const router = express.Router();
const transactionController = require('../controllers/transactionController');

router.post('/', transactionController.createAccount);
router.get('/:account_id', transactionController.getAllTransactions);
router.post('/deposit/:account_id', transactionController.deposit);
router.post('/withdraw/:account_id', transactionController.withdraw);
router.post('/transfer', transactionController.transfer);

module.exports = router;