const transaction = require('../models/transaction');

exports.createAccount = function(req,res) {
    console.log(req.body);
    if (!req.body.account_id) {
        return res.status(400).json({ error: 'account_id is required' });
    }
    if (!req.body.transaction_type) {
        return res.status(400).json({ error: 'transaction_type is required' });
    }
      if (!req.body.amount) {
        return res.status(400).json({ error: 'amount is required' });
    }

    const newTransaction = {
        account_id: req.body.account_id,
        transaction_type: req.body.transaction_type,
        amount: req.body.amount,
        transaction_date: req.body.transaction_date,
        description: req.body.description,
    };

    console.log("-------------------------------");
    console.log(newTransaction);
    transaction.add(newTransaction, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        res.status(201).json({message: 'transaction created successfully',transaction: result
        });
    });
    
};

exports.getAllTransactions=function(req,res){
    const accountId=req.params.account_id;
    transaction.getAll(accountId,function(err,transactions){
        if(err){
            res.status(500).json({error:err.message});
        }else{
            res.status(200).json({transactions:transactions});
        }
    });
}
exports.deposit = function(req, res) {
    const accountId = req.params.account_id;
    const amount = req.body.amount;
    const description = req.body.description || 'Deposit';

    transaction.deposit(accountId, amount, description, function(err, result) {
        if (err) {
            return res.status(500).json({ error: err.message });
        }
        res.json({ status: 'success', message: 'Deposit successful', new_balance: result.newBalance });
    });
};

exports.withdraw = function(req, res) {
    const customerId =req.card_req.customer_id; 
    const cardId = req.card_req.card_id;
    const accountId = req.params.account_id;
    const amount = req.body.amount;
    const description = req.body.description || 'Withdrawal';
    console.log("Withdraw request received:", { accountId, amount, description ,customerId, cardId});

    transaction.withdraw(accountId, amount, description,customerId,cardId, function(err, result) {
        if (err) {
            if (err.type === 'INSUFFICIENT_FUNDS') {
                return res.status(400).json({ error: 'Insufficient funds' });
            }

            if (err.type === 'CREDIT_LIMIT_EXCEEDED') {
                return res.status(400).json({ error: 'Credit limit exceeded' });
            }
            return res.status(500).json({ error: err.message });
        }
        res.json({ status: 'success', message: 'Withdrawal successful', new_balance: result.newBalance });
    });
};

exports.transfer = function(req, res) {
    const fromAccountId = req.body.from_account_id;
    const toAccountId = req.body.to_account_id;
    const amount = req.body.amount;
    const description = req.body.description || 'Transfer';
    const cardId = req.card_req.card_id;   
    console.log("Transfer request received:", { fromAccountId, toAccountId, amount, description, cardId });
  
    transaction.transfer(fromAccountId,toAccountId, amount, description,cardId, function(err, result) {
        if (err) {
            if (err.type === 'INSUFFICIENT_FUNDS') {
                return res.status(400).json({ error: 'Insufficient funds' });
            }
            return res.status(500).json({ error: err.message });
        }
        res.json({status: 'success', message: 'Transfer successful', new_balance: result.newBalance });
    });
    
    
};
