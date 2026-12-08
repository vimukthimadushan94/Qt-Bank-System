const Card = require('../models/cards');
const customer = require('../models/customers');
const bcrypt = require('bcrypt');

exports.createCard = async (req, res) => {

    if(!req.body.customer_id ){
        return res.status(400).json({error:'Customer ID is required'});
    }

    if(!req.body.card_number) {
        return res.status(400).json({error:'Card number is required'});
    }
    if(!req.body.pin_hash) {
        return res.status(400).json({error:'PIN is required'});
    }

    if(!req.body.card_type) {
        return res.status(400).json({error:'Card type is required'});
    }

    if(!req.body.credit_limit) {
        return res.status(400).json({error:'Credit limit is required'});
    }

    try {
        const saltRounds = 10;
        const hashedPin = await bcrypt.hash(req.body.pin_hash, saltRounds);
        const newCard = {
            customer_id: req.body.customer_id,
            card_number: req.body.card_number,
            card_type: req.body.card_type,
            credit_limit: req.body.credit_limit,
            pin_hash: hashedPin  
        };

        customer.getById(req.body.customer_id,function(err,customer){
            if(err){
                res.status(500).json({error:err.message});
            }else if(!customer){
                res.status(404).json({error:'Customer not found'});
            }else{
                Card.add(newCard, (err, result) => {
                    if (err) {
                        console.error('Error creating card:', err.sqlMessage);
                        return res.status(500).json({ error: 'This card already exists' });
                    }
                    return res.status(201).json({
                        message: 'Card created successfully',
                        card: result
                    });
                });
            }
        });


    } catch (err) {
        console.error('Error creating card:', err);
        return res.status(500).json({ error: 'Failed to create card' });
    }
};

exports.checkCardValidity = async (req, res) => {
    const { card_number } = req.body;
    if (!card_number) {
        return res.status(400).json({ error: 'Card number is required' });
    }

    try {
        Card.getByCardNumber(card_number, (err, card) => {
            if (err) {
                console.error('Error checking card validity:', err);
                return res.status(500).json({ error: 'Failed to check card validity' });
            }
            if (!card) {
                return res.status(404).json({ error: 'Card not found' });
            }
            return res.status(200).json({ valid: true, card });
        });
    } catch (err) {
        console.error('Error checking card validity:', err);
        return res.status(500).json({ error: 'Failed to check card validity' });
    }
};

exports.getCardInfoByTokens = async (req, res) => {
    const card_number  = req.card_req.card_id;
    if (!card_number) {
        return res.status(400).json({ error: 'Card number is required' });
    }   

    try {
        Card.getByCardNumber(card_number, (err, card) => {
            if (err) {
                console.error('Error retrieving card info:', err);
                return res.status(500).json({ error: 'Failed to retrieve card info' });
            }   
            if (!card) {
                return res.status(404).json({ error: 'Card not found' });
            }   
            return res.status(200).json({ "card":card,"status":"success" });
        });
    } catch (err) {
        console.error('Error retrieving card info:', err);
        return res.status(500).json({ error: 'Failed to retrieve card info' });
    }
};

exports.deactivateCard = async (req, res) => {
    const { card_number } = req.body;
    if (!card_number) {
        return res.status(400).json({ error: 'Card number is required' });
    }

    try {
        Card.deactivateCard(card_number, (err, result) => {
            if (err) {
                console.error('Error deactivating card:', err);
                return res.status(500).json({ error: 'Failed to deactivate card' });
            }
            return res.status(200).json({status: "success", message: 'Card deactivated successfully' });
        });
    } catch (err) {
        console.error('Error deactivating card:', err);
        return res.status(500).json({ error: 'Failed to deactivate card' });
    }
};
