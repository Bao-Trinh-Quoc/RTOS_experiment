#Explain

im trying to setup a preemptive RTOS example.

task 1 will have lower priority and task 2 will have higher priority.

use main to control both task, suspend then resume task 2, delete task 1


output:

Hello, FreeRTOS on Ardu*ino!
**********
H*ello,* Free*RTOS *on Ar*duino*!
****
Hello, FreeRTOS on Arduino!
**
He*llo, *FreeR*TOS o*n Ard*uino!*
**********
Hello*, Fre*eRTOS* on Arduino!

Hello, FreeRTOS on Arduino!
********
H*ello,* Free*RTOS *on Ar*duino*!
*******
Hello, FreeRTOS on Arduino!


if i did like the exampl;e of shawn hymel, it won't output the preemptive behavior.
so i need to make task 1 slow by adding a delay in the task 1 loop.