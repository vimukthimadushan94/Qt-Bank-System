const db = require('../database');

const transaction={
    add:function(transaction,callback){
        return db.query(
            'INSERT INTO transactions (account_id, transaction_type, amount, transaction_date, description) VALUES (?, ?, ?, ?, ?)',
            [transaction.account_id, transaction.transaction_type, transaction.amount, transaction.transaction_date, transaction.description],
            callback
        );
    },
    getAll:function(accountId,callback){
        return db.query('SELECT * FROM transactions WHERE account_id = ? ORDER BY transaction_date DESC', [accountId], callback);
    },


deposit: function(accountId, amount, description, callback) {
    amount = Number(amount);

    if (isNaN(amount) || amount <= 0) {
        return callback(new Error('Deposit amount must be positive'));
    }
    db.query(
        'UPDATE accounts SET balance = balance + ? WHERE account_id = ?',
        [amount, accountId],
        function(err) {
            if (err) return callback(err);

            db.query(
                'INSERT INTO transactions (account_id, transaction_type, amount, description) VALUES (?, ?, ?, ?)',
                [accountId, 'deposit', amount, description],
                function(err2) {
                    if (err2) return callback(err2);

                    db.query(
                        'SELECT balance FROM accounts WHERE account_id = ?',
                        [accountId],
                        function(err3, rows) {
                            if (err3) return callback(err3);
                            callback(null, { newBalance: rows[0].balance });
                        }
                    );
                }
            );
        }
    );
},

withdraw: function(accountId, amount, description, customerId, cardId, callback) {
    amount = Number(amount);

    if (isNaN(amount) || amount <= 0) {
        return callback(new Error('Withdraw amount must be positive'));
    }

    db.query(
        `SELECT a.balance,a.account_type, c.credit_limit, c.card_type
         FROM accounts a
         JOIN cards c ON c.card_number = ?
         WHERE a.account_id = ? AND a.customer_id = ?`,
        [cardId, accountId, customerId],
        function(err, rows) {
            if (err) return callback(err);
            if (rows.length === 0) return callback(new Error('Account or card not found'));

            const { balance, account_type, credit_limit, card_type } = rows[0];
            const balanceNum = Number(balance);
            const creditLimitNum = Number(credit_limit);
            console.log(`Withdraw attempt: balance=${balanceNum}, account_type=${account_type}, credit_limit=${creditLimitNum}, card_type=${card_type}, requestedAmount=${amount}`);

            if ((card_type === 'credit'||card_type === 'multi') && account_type === 'credit') {
                const availableCredit = creditLimitNum + balanceNum;

                console.log(`Credit card withdrawal: balance=${balanceNum}, account_type=${account_type}, availableCredit=${availableCredit}, requestedAmount=${amount}`);

                if (amount > availableCredit) {
                    return callback({ type: 'CREDIT_LIMIT_EXCEEDED' });
                }
            }

            else if ((card_type === 'debit'||card_type === 'multi') && account_type === 'debit') {
                if (balance < amount) {
                    return callback({ type: 'INSUFFICIENT_FUNDS' });
                }
            }
   
            db.query(
                'UPDATE accounts SET balance = balance - ? WHERE account_id = ?',
                [amount, accountId],
                function(err2) {
                    if (err2) return callback(err2);

                    db.query(
                        `INSERT INTO transactions 
                        (account_id, transaction_type, amount, description) 
                        VALUES (?, ?, ?, ?)`,
                        [accountId, 'withdrawal', amount, description],
                        function(err3) {
                            if (err3) return callback(err3);

                            db.query(
                                'SELECT balance FROM accounts WHERE account_id = ?',
                                [accountId],
                                function(err4, rows2) {
                                    if (err4) return callback(err4);

                                    callback(null, {
                                        newBalance: rows2[0].balance
                                    });
                                }
                            );
                        }
                    );
                }
            );
        }
    );
},

transfer: function(fromAccountId,toAccountId, amount, description, cardId, callback) {
    amount = Number(amount);

    if (isNaN(amount) || amount <= 0) {
        return callback(new Error('Transfer amount must be positive'));
    }

    db.query(
        `SELECT a.balance,a.account_type, c.credit_limit, c.card_type
         FROM accounts a
         JOIN cards c ON c.card_number = ?
         WHERE a.account_id = ?`,
        [cardId, fromAccountId],
        function(err, rows) {
            if (err) return callback(err);
            if (rows.length === 0) return callback(new Error('Account or card not found'));

            const { balance, account_type, credit_limit, card_type } = rows[0];
            const balanceNum = Number(balance);
            const creditLimitNum = Number(credit_limit);
            console.log(`Transfer attempt: balance=${balanceNum}, account_type=${account_type}, credit_limit=${creditLimitNum}, card_type=${card_type}, requestedAmount=${amount}`);

            if ((card_type === 'credit'||card_type === 'multi') && account_type === 'credit') {
                const availableCredit = creditLimitNum + balanceNum;

                console.log(`Credit card transfer: balance=${balanceNum}, account_type=${account_type}, availableCredit=${availableCredit}, requestedAmount=${amount}`);

                if (amount > availableCredit) {
                    return callback({ type: 'CREDIT_LIMIT_EXCEEDED' });
                }
            }

            else if ((card_type === 'debit'||card_type === 'multi') && account_type === 'debit') {
                if (balance < amount) {
                    return callback({ type: 'INSUFFICIENT_FUNDS' });
                }
            }
   
            db.query(
                'UPDATE accounts SET balance = balance - ? WHERE account_id = ?',
                [amount, fromAccountId],
                function(err2) {
                    if (err2) return callback(err2);

                    db.query(
                        'UPDATE accounts SET balance = balance + ? WHERE account_id = ?',
                        [amount, toAccountId],
                        function(err3) {
                            if (err3) return callback(err3);
                            db.query(
                                'INSERT INTO transactions (account_id, transaction_type, amount, description) VALUES (?, ?, ?, ?)',
                                [fromAccountId, 'transfer', amount, description],
                                function(err4) {
                                    if (err4) return callback(err4);
                                    callback(null, { message: 'Transfer completed successfully' });
                                }
                            );
                        }
                    );
                }
            );
        }
    );
    /**
    amount = Number(amount);

    if (isNaN(amount) || amount <= 0) {
        return callback(new Error('Transfer amount must be positive'));
    }
    db.query(
        'SELECT balance FROM accounts WHERE account_id = ?',
        [fromAccountId],
        function(err, rows) {
            if (err) return callback(err);
            if (rows.length === 0) return callback(new Error('Source account not found'));

            const currentBalance = rows[0].balance;
            if (currentBalance < amount) {
                return callback({ type: 'INSUFFICIENT_FUNDS' });
            }
            db.query(
                'UPDATE accounts SET balance = balance - ? WHERE account_id = ?',
                [amount, fromAccountId],
                function(err2) {
                    if (err2) return callback(err2);
                    db.query(
                        'UPDATE accounts SET balance = balance + ? WHERE account_id = ?',
                        [amount, toAccountId],
                        function(err3) {
                            if (err3) return callback(err3);
                            db.query(
                                'INSERT INTO transactions (account_id, transaction_type, amount, description) VALUES (?, ?, ?, ?)',
                                [fromAccountId, 'transfer', amount, description],
                                function(err4) {
                                    if (err4) return callback(err4);
                                    callback(null, { message: 'Transfer completed successfully' });
                                }
                            );
                        }
                    );
                }
            );

        }
    );
     */
}
    

}

module.exports=transaction;
