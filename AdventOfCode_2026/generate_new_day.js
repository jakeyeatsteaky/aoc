const fs = require("fs");
const constants = require('node:constants');
const { Command } = require('commander');

const DAYS_DOC = './next_day.txt';
const CMAKE_PATH = "./CMakeLists.txt";

function get_default_day() {
    const upcoming = fs.readFileSync(DAYS_DOC, 'utf8', (err) => {
        if (err) {
            console.log(`Failed to read file: ${DAYS_DOC}`);
            return 0;
        }
    });

    const next = String(Number(upcoming) + 1);

    fs.writeFileSync(DAYS_DOC, '');
    fs.writeFileSync(DAYS_DOC, next, (err) => {
        if (err) {
            console.log(`Failed to write to file ${DAYS_DOC}`);
        } else {
            console.log(`Updated next day to ${next}`);
        }
    });
    return upcoming;
}

function get_main_file_contents(day) {
    
    const fileContents = 
`
#include <iostream>

/*
    Day ${day}
    Part 1:
    Part 2: 
*/

int main() {
    std::cout << "Hello world" << std::endl;
    return 0;
}
`;
    return fileContents;
}

function get_think_file_contents(day) {
    const fileContents = 
`
# Day ${day}
`;
    return fileContents;
}

function update_cmake(day) {
    let existingCmake = fs.readFileSync(CMAKE_PATH, 'utf8', (err) => {
        if (err) {
            console.log(`Failed to read file: ${CMAKE_PATH}`);
            return 0;
        }
    });

    // write new option
    const findOption = "#!!Option!!#";
    const optPos = existingCmake.search(findOption);
    
    if (optPos == -1) {
        console.error("Failed to update cmake. Missing match token");
        return;
    }
    const newOption = `option(DAY_${day} ON)\n`;
    existingCmake = existingCmake.slice(0, optPos) + newOption + existingCmake.slice(optPos);
    
    //write new source
    const findSource = "#!!!Source!!!#";
    const newSource = `elseif(DAY_${day})\n\tset (SOURCES \${SOURCES} "./Day${day}/main.cpp")\n`;
    const sourcePos = existingCmake.search(findSource);
    
    existingCmake = existingCmake.slice(0, sourcePos) + newSource + existingCmake.slice(sourcePos);

    fs.writeFileSync(CMAKE_PATH, '');
    fs.writeFileSync(CMAKE_PATH, existingCmake, 'utf8');
    console.log("Updated Cmake file");
}

function generate_new_day(day) {
    const dayToGenerate = (day ?? get_default_day()); 
    const dirName = `Day${dayToGenerate}`;

    fs.mkdirSync(dirName, {recursive: true}, (error) => {
            if (error) {
                console.log(error);
            } else {
                console.log(`Creating a new dir at ${dirName}`);
            }
        });
    // fs.accessSync(dirName,constants.R_OK | constants.W_OK, (error) => {
    // if (error) {
    //     // expected dir does not exist -- create it
    //     fs.mkdirSync(dirName, {recursive: true}, (error) => {
    //         if (error) {
    //             console.log(error);
    //         } else {
    //             console.log(`Creating a new dir at ${dirName}`);
    //         }
    //     });
    // } else {
    //     console.log(`Dir already exists at: ${dirName}`)
    // }

    const mainFile = `${dirName}/main.cpp`;
    const thinkFile = `${dirName}/thinking.md`;

    fs.writeFileSync(mainFile, get_main_file_contents(dayToGenerate), 'utf8');
    fs.writeFileSync(thinkFile, get_think_file_contents(dayToGenerate), 'utf8');

    update_cmake(dayToGenerate);

// });

}

const program = new Command(); 

program
    .name('generate-new-day')
    .description('Auto-gen a new day for AOC w/ staged files')
    .option('--day <day>', 'specify the day to create')

const day = program.option.day;
generate_new_day(day);