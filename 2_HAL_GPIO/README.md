# Self-Assessment: STM32 HAL Blink Firmware

Complete the following exercises based on the original GPIO control code. Test your knowledge of the STM32 Hardware Abstraction Layer (HAL).

## Exercise 1: The Main Loop Logic
Context: In the original code, the LED turns on and off only once because the instructions are outside the main loop.
Task: Move and complete the code so that the LED blinks indefinitely with a 500ms delay between states.

```c
int main(void){ 
  HAL_Init();
  GPIO_init();

  while (1) {
    // 1. Write the function to set the pin HIGH (ON)
    _______________________________________________________

    HAL_Delay(500);

    // 2. Write the function to set the pin LOW (OFF)
    _______________________________________________________

    HAL_Delay(500);
  }
}
```
## Exercise 2: Clock and Peripheral Configuration
Context: Before using a GPIO, we must enable its clock and define its parameters.
Task: Fill in the missing lines in the initialization function to enable the Port A clock and initialize the pin.

```c
void GPIO_init(void) {
  // 1. Enable the GPIOA peripheral clock
  ____________________________________;

}

```

## Exercise 3: GPIO Write Parameters
Context: The HAL_GPIO_WritePin function requires three specific arguments.
Task: Identify the missing or incorrect parameters in the following lines to control pin PA5.
```c
To turn ON: HAL_GPIO_WritePin(______, ______, ___________);

To turn OFF: HAL_GPIO_WritePin(______, __________, ___________);
```


## Exercise 4: Structural Analysis
Context: The GPIO_InitTypeDef structure defines the physical behavior of the pin.
Task: If you wanted to change the pin configuration to use an internal Pull-Up resistor, which value should you assign to the .Pull property?

```c
// Modify the line below with the correct HAL constant
blink.Pull = ____________________; 
blink.Alternate = ____________________; 
blink.Mode = ____________________; 
blink.Pull = ____________________; 
blink.Speed = ____________________; 
```

## Exercise 5: The System Heartbeat 

Context: The HAL_Delay() function relies on a continuous background timer to count milliseconds. This is managed by the ARM Cortex SysTick timer, which triggers a hardware interrupt periodically (usually every 1 millisecond).
Task: Fill in the missing HAL function inside the Interrupt Service Routine (ISR) that increments the system's global time counter.
```c
void SysTick_Handler(void) {
  // Increment the internal HAL tick counter
  ____________________();
}
```