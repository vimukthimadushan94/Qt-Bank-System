const express = require('express');
const router = express.Router();
const customercontroller = require('../controllers/customerController');
const authMiddleware = require('../middleware/auth');

router.post('/',customercontroller.createCustomer);

router.get('/', customercontroller.getAllCustomers);
router.get('/:id',authMiddleware, customercontroller.getCustomerById);
router.put('/:id',authMiddleware, customercontroller.updateCustomer);
router.delete('/:id',authMiddleware, customercontroller.deleteCustomer);


module.exports = router;