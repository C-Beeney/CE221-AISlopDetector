# AI Slop detector

AI Slop detector application for my CE221 Uni of Essex introduction to C++ module.

## NOTICE

This is the least professional README I have ever written.

## BUILD

This project uses my own build system. No, this is not a good idea, but I think it's cool. 
If you want to build this project normally, you can use a command like this:  
c++ `find ex1 | grep cxx` -o out -Iex1/Source -Iex1/Header -DCOMPLY_WITH_ASSIGNMENT -std=c++23  
If you manage to fandangle my build system into working you can build and run like this:  
sh 3bs build

## RUN

Run the program you built :)

FYI: I have soft-linked shared/ into ex1/ so you can run it from the assignment root _and_ within ex1/
