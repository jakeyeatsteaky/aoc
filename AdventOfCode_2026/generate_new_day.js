const fs = require("fs");
const process = require('node:process'); // https://nodejs.org/docs/latest/api/process.html#process_process_argv

const path = "./newpath";


process.argv.forEach((val, index) => {
    console.log(`${val}, ${index}`);
});


fs.access(path, (error) => {
    if (error) {
        // expected dir does not exist -- create it
        fs.mkdir(path, {recursive: true}, (error) => {
            if (error) {
                console.log(error);
            } else {
                console.log(`Creating a new dir at ${path}`);
            }
        });
    } else {
        console.log(`Dir already exists at: ${path}`)
    }
});

