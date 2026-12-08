var express = require('express');
var path = require('path');
var cookieParser = require('cookie-parser');
var logger = require('morgan');
const dotenv=require('dotenv');

var indexRouter = require('./routes/index');
var customersRouter = require('./routes/customers');
var accountsRouter = require('./routes/accounts');
var cardsRouter = require('./routes/cards');
var loginRouter = require('./routes/login');

var transactionRouter = require('./routes/transactions'); //?
var app = express();

app.use(logger('dev'));
app.use(express.json());
dotenv.config();
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

const authMiddleware = require('./middleware/auth');

app.use('/', indexRouter);
app.use('/customers',customersRouter);
app.use('/accounts', accountsRouter);
app.use('/cards', cardsRouter);
app.use('/login', loginRouter);
app.use('/transaction',authMiddleware, transactionRouter); 
module.exports = app;
