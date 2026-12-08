const customer= require('../models/customers');


exports.createCustomer=function(req,res){
    if(!req.body.first_name ){
        return res.status(400).json({error:'Add first name'});
    }
    if(!req.body.last_name ){
        return res.status(400).json({error:'Add last name'});
    }
    
    const newCustomer={
        first_name:req.body.first_name,
        last_name:req.body.last_name,
        address:req.body.address
    };
    customer.add(newCustomer,function(err,result){
        if(err){
            res.status(500).json({error:err.message});
        }else{
            res.status(201).json({message:'Customer created successfully',customer:result});
        }
    });
}

exports.getAllCustomers=function(req,res){
    customer.getAll(function(err,customers){
        if(err){
            res.status(500).json({error:err.message});
        }else{
            res.status(200).json({status:'success',customers:customers});
        }
    });
}

exports.getCustomerById=function(req,res){
    const customerId=req.params.id;
    customer.getById(customerId,function(err,customer){
        if(err){
            res.status(500).json({error:err.message});
        }else if(!customer){
            res.status(404).json({error:'Customer not found'});
        }else{
            res.status(200).json({customer:customer});
        }
    });
}

exports.updateCustomer=function(req,res){
    const customerId=req.params.id;
    const updatedCustomer={
        first_name:req.body.first_name,
        last_name:req.body.last_name,
        address:req.body.address
    };
    customer.update(customerId,updatedCustomer,function(err,result){
        if(err){   
            res.status(500).json({error:err.message});  
        }else if(result.affectedRows===0){
            res.status(404).json({error:'Customer not found'});
        }else{
            res.status(200).json({message:'Customer updated successfully'});
        }
    });
}

exports.deleteCustomer=function(req,res){
    const customerId=req.params.id; 
    customer.delete(customerId,function(err,result){
        if(err){
            res.status(500).json({error:err.message});
        }else if(result.affectedRows===0){
            res.status(404).json({error:'Customer not found'});
        }else{
            res.status(200).json({message:'Customer deleted successfully'});
        }
    });
}

