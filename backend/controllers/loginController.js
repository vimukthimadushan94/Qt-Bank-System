const Card = require('../models/cards');
const bcrypt = require('bcrypt');
const jwt = require('jsonwebtoken');

exports.login = (req, res) => {
    const { card_number, pin } = req.body;
    
    Card.getByCardNumber(card_number, async (err, card) => {
        if (err) {
            return res.status(500).json({ error: err.message });
        }

        if (!card) {
            return res.status(404).json({ error: 'Card not found' });
        }

        try {
            const isMatch = await bcrypt.compare(pin, card.pin_hash);
            console.log("card from DB:", card);
            if (!isMatch) {
                return res.status(401).json({ error: 'Invalid PIN' });
            }

            const token = jwt.sign(
                {
                    card_id: card.card_number,
                    customer_id: card.customer_id
                },
                process.env.JWT_SECRET,
                { expiresIn: '1h' }
            );

            return res.json({
                message: 'Login successful',
                token,
                status: 'success'
            });

        } catch (error) {
            console.error('Login error:', error);
            return res.status(500).json({ error: 'Login failed' });
        }
    });
};