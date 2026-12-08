const db = require('../database');

const Card={
    add: function (card, callback) {

    db.query(
            'INSERT INTO cards (customer_id, card_number, card_type, credit_limit, pin_hash) VALUES (?, ?, ?, ?, ?)',
            [card.customer_id, card.card_number, card.card_type, card.credit_limit, card.pin_hash],
            function (err, result) {
                if (err) return callback(err);

                const cardId = result.insertId;
                console.log('Card inserted with ID:', cardId);

                db.query(
                    'SELECT account_id, account_type FROM accounts WHERE customer_id = ?',
                    [card.customer_id],
                    function (err, accounts) {
                        if (err) return callback(err);

                        let inserts = [];

                        if (card.card_type === 'credit') {
                            const creditAccount = accounts.find(a => a.account_type === 'credit');
                            
                            if (creditAccount) {
                                inserts.push([cardId, creditAccount.account_id]);
                            }
                        } 
                        else if (card.card_type === 'debit') {
                            const debitAccount = accounts.find(a => a.account_type === 'debit');
                            if (debitAccount) {
                                inserts.push([cardId, debitAccount.account_id]);
                            }
                        } 
                        else if (card.card_type === 'multi') {
                            const creditAccount = accounts.find(a => a.account_type === 'credit');
                            const debitAccount = accounts.find(a => a.account_type === 'debit');
                            console.log('Credit Account:', creditAccount);
                            console.log('Debit Account:', debitAccount);

                            if (creditAccount) {
                                    inserts.push([cardId, creditAccount.account_id]);
                            }
                            if (debitAccount) {
                                inserts.push([cardId, debitAccount.account_id]);
                            }
                        }

                        if (inserts.length === 0) {
                            return callback(new Error('No matching accounts found'));
                        }

                        console.log('Inserting into card_accounts:', inserts);

                        db.query(
                            'INSERT INTO card_accounts (card_id, account_id) VALUES ?',
                            [inserts],
                            function (err, result) {
                                if (err) return callback(err);
                                return callback(null, { cardId, linkedAccounts: inserts.length });
                            }
                        );
                    }
                );
            }
        );
    },

    getByCardNumber:function(card_number,callback){
        console.log("BODY:", card_number);
        return db.query('SELECT * FROM cards WHERE card_number = ? AND is_active = 1', [card_number], function(err, results){
            if(err){
                return callback(err);
            }else if(results.length === 0){
                return callback(null, null);
            }else{
                return callback(null, results[0]);
            }
        });
    },

    deactivateCard: function(card_number, callback) {
        return db.query(
            'UPDATE cards SET is_active = 0 WHERE card_number = ?',
            [card_number],
            function(err, result) {
                if (err) return callback(err);
                return callback(null, result);
            }
        );
    }
};

module.exports=Card;