const express=  require("express");
const app = express();
const router = express.Router();

app.use("/home", router);

router.post("/about",(req,res,next)=>{
    next();
    console.log("POST 1 about");
    next();
}, (req,res)=>{
    console.log("POST 2 about");
})

app.all("/about",(req,res)=>{
    console.log("All");
})

app.listen(3000);