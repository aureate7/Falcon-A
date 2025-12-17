Falcon-A, a three-priority queue scheduler optimized based on Pigeon.
# How to use Falcon-A simulator

## File Structure
The Pigeon simulator includes 9 files
+ falcon-A.cpp       -----the main program of pigeon.
+ job.h            -----the parameter set up head file
+ WORK.h           -----the class of a workerMASTER.h         -----the class of a master
+ DIST.h           -----the class of a distributor
+ global.h         -----the simulator setup head file
+ List.h           -----the class of list
+ List.cpp         -----the functions of list
+ cal_result.cpp   -----the file used to calculate the result, given 50, 90 and 99th percentile

## Instructions
The following instructions are on how to complile and run the simulator, different systems may be different.
The above 8 files can be complied as 
```bash
g++ falcon-A.cpp -lm -o falcon
```
pigeon is a complied file, can be run as `./falcon`

Using cal_result.cpp compile: 
```bash
g++ cal_result.cpp -lm -o cal
```
run: `./cal`

## Generation of data
Use python to generate the data.`pigeon_data.py` can generate pigeon data without field of priority, and `pigeon_data2.py` contains the field of priority. Then, you can also use `add_pigeon_pri.py` to add field of priority after the field of average execute time in pigeon data if you want. Of course, you can use `modify_pigeon_pri.py` to modify the priority. 

## Contact
- Zhijun Wang <zhijun.wang@uta.edu> before updating pigeon
- Jinzong Mo <moojinzg@gmail.com> after updating pigeon, e.g. Falcon/Falcon-A
