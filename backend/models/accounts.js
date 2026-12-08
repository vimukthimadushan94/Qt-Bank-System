const db = require('../database');

const accounts = {
    add: function(account,callback) {
        const existingAccountQuery = 'SELECT * FROM accounts WHERE customer_id = ? AND account_type = ?';
        db.query(existingAccountQuery, [account.customer_id, account.account_type], function(err, results) {
            if (err) {
                return callback(err);
            }
            if (results.length > 0) {
                return callback(new Error('Account already exists for this customer and type'));
            }
            return db.query(
                'INSERT INTO accounts (customer_id, balance, account_type) VALUES (?, ?, ?)',
                [account.customer_id, account.balance, account.account_type],
                callback
            );
        });
    },
    delete: function(id, callback) {
        return db.query(
            'DELETE FROM accounts WHERE account_id = ?',
            [id],
            callback
        );
    },
    getOwnDebitOrCreditAccount: function(cardnumber, accountType, callback) {
        return db.query(
            `SELECT a.*, c.*, cd.credit_limit
            FROM cards cd
            JOIN card_accounts ca ON cd.card_id = ca.card_id
            JOIN accounts a ON ca.account_id = a.account_id
            JOIN customers c ON a.customer_id = c.customer_id
            WHERE cd.card_number = ? 
            AND a.account_type = ?
            ORDER BY a.account_id DESC
            LIMIT 1`,
            [cardnumber, accountType],
            callback
        );
    },

    getAll: function(customerId, callback) {
    return db.query(
        `SELECT accounts.*, customers.first_name, customers.last_name 
         FROM accounts 
         JOIN customers ON accounts.customer_id = customers.customer_id 
         WHERE NOT accounts.customer_id = ?`,
        [customerId],
        callback
    );
}

};

module.exports = accounts;
