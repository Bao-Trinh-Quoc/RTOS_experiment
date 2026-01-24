Using FreeRTOS, create two separate tasks. One listens for an integer over UART (from the Serial Monitor) and sets a variable when it sees an integer. The other task blinks the onboard LED (or other connected LED) at a rate specified by that integer. In effect, you want to create a multi-threaded system that allows for the user interface to run concurrently with the control task (the blinking LED).


If the user sends a new frequency while the LED is in the "OFF" phase, the task has to finish that vTaskDelay, loop back to the top, and then it sees the new frequency.


 What if you wanted the LED to update instantly, even if it was in the middle of a long 10-second blink?