const account = require('../models/accounts');

exports.createAccount = function(req,res) {
    if (!req.body.customer_id) {
        return res.status(400).json({ error: 'customer_id is required' });
    }
    if (!req.body.account_type) {
        return res.status(400).json({ error: 'account_type is required' });
    }

    if (!req.body.balance) {
        req.body.balance = 0;
    }

    const newAccount = {
        customer_id: req.body.customer_id,
        balance: req.body.balance,
        account_type: req.body.account_type
    };

    account.add(newAccount, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        res.status(201).json({message: 'Account created successfully',account: result
        });
    });
};

exports.deleteAccount = function(req, res) {
    const id = req.params.id;

    account.delete(id, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        if (result.affectedRows === 0) {
            return res.status(404).json({ error: 'Account not found' });
        }
        res.json({ message: 'Account deleted successfully' });
    });
};

exports.getOwnAccount = function(req, res) {
    const cardNumber = req.card_req.card_id;
    const accountType = req.params.account_type;
    account.getOwnDebitOrCreditAccount(cardNumber, accountType, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        res.json({ status: 'success', account: result });
    });
};

exports.getAllAccounts = function(req, res) {
    const customerId = req.card_req.customer_id;
    account.getAll(customerId, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        res.json({ status: 'success', accounts: result });
    });
}
