const db = require('../database');

const customer={
    add:function(customer,callback){
        return db.query(
            'INSERT INTO customers (first_name, last_name, address) VALUES (?, ?, ?)',
            [customer.first_name, customer.last_name, customer.address],
            callback
        );
    },

    getAll:function(callback){
        return db.query('SELECT * FROM customers', callback);
    },

    getById:function(id,callback){
        return db.query('SELECT * FROM customers WHERE customer_id = ?', [id], function(err, results){
            if(err){
                return callback(err);
            }else if(results.length === 0){
                return callback(null, null);
            }else{
                return callback(null, results[0]);
            }
        });
    },

    update:function(id,customer,callback){
        return db.query(
            'UPDATE customers SET first_name = ?, last_name = ?, address = ? WHERE customer_id = ?',
            [customer.first_name, customer.last_name, customer.address, id],
            callback
        );
    },

    delete:function(id,callback){
        return db.query('DELETE FROM customers WHERE customer_id = ?', [id], callback);
    }
};

module.exports=customer;