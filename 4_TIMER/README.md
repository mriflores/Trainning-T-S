# Hardware Timers and Polling with STM32 HAL

Complete the following exercises based on the TIM10 control code for the NUCLEO-F401RE board. Test your knowledge of timer frequencies, registers, and hardware polling.

---

## Theoretical Introduction: How Timers Work

A hardware timer is essentially a high-speed counter that increments its value synchronized with the microcontroller's internal clock. Instead of wasting CPU cycles with arbitrary software loops (like `for` loops), a timer counts precisely up to a specific value defined by the developer. When it reaches that value, it triggers an **Update Event (UEV)**, resets to zero, and starts counting again.

To control the speed and duration of the timer, the internal clock frequency ($f_{CLK}$, which defaults to 16 MHz on the NUCLEO-F401RE) passes through two main 16-bit registers:
1. **Prescaler (PSC):** Divides the incoming clock frequency to slow down the counter.
2. **Auto-Reload Register (ARR / Period):** Defines the target value the counter must reach before overflowing and resetting.

The total time ($T$) required for the timer to complete one full cycle is governed by the following formula:

$$T = \frac{(PSC + 1) \times (ARR + 1)}{f_{CLK}}$$

**Goal:** To achieve a perfect **5-second delay** with a 16 MHz clock and toggle the state of the LED user. 

---

## Exercise 1: Clock Prescaler Configuration

**Context:** The raw internal clock frequency of 16 MHz is too fast for a 16-bit register to count 5 seconds directly. We must use the Prescaler to slow it down. Remember that hardware counters are 0-indexed, meaning we must subtract 1 from our mathematical target. Once the clock frequency is divided by the Prescaler, the counter increments every step. The Period parameter determines the maximum threshold value before the counter resets back to 0 and triggers the Update Interrupt Flag (UIF)

**Task:** Fill in the missing value to set the Prescaler so the timer clock ticks at a slower, manageable frequency.

**Hint:** Search TIM_HandleTypeDef and how is defined; go to INIT and then try to finish all the values that are necessary. 

```c
static void TIM10_Init(void)
{
  htim10.Instance = TIM10;
  
  // 1. Set the Prescaler value 
  htim10.
  // 2. Set the CounterMode to Up  

  // 3. Set the ARR register that is called Period

  HAL_TIM_Base_Init(&htim10);
}
```

## Exercise 3: Activating the Timer Peripheral
**Context**: Configuring the TIM_HandleTypeDef structure only loads the configuration parameters into memory. It does not actually start the physical hardware counter inside the microchip.

**Task**: Write the correct HAL function to initialize and start the base timer in blocking/polling mode.

```c
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  GPIO_Init();
  TIM10_Init();

  // 1. Write the HAL function to start the base timer counter
  _________________________( &htim10 );

  while (1) {
     // Main loop logic
  }
}
```

## Exercise 4: Polling the Status Register
**Context**: In a polling-based architecture, the CPU enters a tight while loop that constantly monitors the hardware. It actively waits for the Update Interrupt Flag (TIM_SR_UIF) inside the Status Register (SR) of TIM10 to switch to 1, indicating that 5 seconds have elapsed.

**Task**: Complete the logical condition to keep the CPU waiting until the flag is raised by the hardware.

**Hint:** Search the correct define to do the mask. Do not do it by yourself try to use those provided by the CMSIS library (stm32f401xe.h)

```c

while (1) {
      
        // 1. Complete the condition to wait for the Update Interrupt Flag (UIF)
        while( !( TIM10->SR & ___________________ ) );
        TIM10->SR =;
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
  }

```
  
## Exercise 5: Resetting the Hardware Flag
**Context**: When the timer overflows, the hardware automatically sets the TIM_SR_UIF flag to 1. Unlike interrupts where the HAL clears flags automatically, in manual polling, the developer must clear the flag manually. If forgotten, the while loop condition from Exercise 4 will immediately pass on the next iteration, causing the LED to toggle instantly instead of waiting another 5 seconds.

**Task**: Fill in the correct value to clear the status register flag right after the waiting loop breaks.
```c

while (1) {
      
        while(!(TIM10->SR & TIM_SR_UIF));
         
        // 1. Clear the Status Register flag so the timer can count again
        TIM10->SR = _________________;
        
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
  }

```