# External Interrupts (EXTI) with STM32 HAL

Complete the following exercises based on the interrupt control code for the NUCLEO-F401RE board. Test your knowledge of the STM32 Hardware Abstraction Layer (HAL) and the Nested Vectored Interrupt Controller (NVIC).

---
## Theoretical Introduction: Understanding Interrupts

In the STM32 architecture, external interrupts are managed by two main hardware components: the **EXTI** and the **NVIC**. The EXTI (Extended Interrupts and Events Controller) monitors specific GPIO pins for sudden voltage changes, such as the falling edge that occurs when you press a physical button. Once it detects this change, it sends an **IRQ** (Interrupt Request) to the NVIC (Nested Vectored Interrupt Controller). The NVIC acts as the processor's traffic manager, evaluating interrupt priorities and commanding the core to immediately pause its current task.

The software response to this event follows a strict, three-step chain of execution: `IRQ Handler -> HAL -> Callback`. First, the processor jumps to the low-level **ISR** (Interrupt Service Routine, such as `EXTI15_10_IRQHandler`). To keep things simple, this routine immediately passes control to the internal **HAL** (Hardware Abstraction Layer) functions, which safely clear the hardware flags so the system doesn't freeze. Finally, the HAL triggers your **Callback** function (`HAL_GPIO_EXTI_Callback`), which is the clean, safe space where you write your custom logic—like toggling an LED.

## Exercise 1: Pin Configuration for Interrupt

**Context:** For a physical button (like the B1 user button on pin PC13) to trigger an interrupt, the pin cannot be configured as a simple input (`GPIO_MODE_INPUT`). It must be configured in a specific interrupt (IT) mode that detects a signal edge (rising, falling, or both).

**Task:** Complete the line of code to configure the pin in falling edge interrupt mode (when the button is pressed).

```c
static void MX_GPIO_Init(void) {

  // 1. Assign the correct mode for falling edge interrupt
  GPIO_InitStruct.Pin = _________________________;
 
  GPIO_InitStruct.Mode = _________________________; 
  GPIO_InitStruct.Pull = _________________________;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);
}
```

## Exercise 2: NVIC Enabling
**Context:** Configuring the GPIO pin is not enough. The microcontroller has a central system called the NVIC (Nested Vectored Interrupt Controller) that manages which interrupts are active and their priorities. Pin PC13 is connected to the EXTI15_10_IRQn interrupt line.

**Task:** Write the necessary HAL function to enable the interrupt in the NVIC after setting its priority.

**Hint:s**  search in the outline stm32f4xx_hal_cortex.c 

```c
     
  HAL_NVIC_ ...;
  HAL_NVIC_ ...;


```
## Exercise 3: The Main Loop
**Context:** Unlike "Polling" based code (where the CPU constantly asks for the button state using HAL_GPIO_ReadPin inside the while loop), an interrupt-based program frees up the processor. The CPU only reacts when the hardware notifies it.

**Task:** What instructions should go inside the main while(1) loop in this purely interrupt-based design? Complete the block.

**Context:**

```c
int main(void) {
  HAL_Init();
  MX_GPIO_Init();
    
  while (1){
    ___________________________________
  }
}

```

## Exercise 4: The Callback Routine (Interrupt Service)
**Context:** When an external interrupt occurs, the HAL handles clearing the flags in the background and calls a specific function (Callback). Since multiple EXTI lines can share the same Callback, you must always check which pin generated the interrupt.

**Task:** Fill in the correct name for the EXTI Callback function and the condition to check if pin 13 triggered it.

**Hint:**  search for HAL_GPIO_EXTI_IRQHandler and which function is calling 

```c

// 1. Fill in the name of the standard HAL Callback function
void _________________________(uint16_t GPIO_Pin) 
{
  // 2. Check if the pin that triggered the interrupt is pin 13
  if(GPIO_Pin == _________________________) {
      
      // Action to perform
      HAL_GPIO_TogglePin(_________________________);
      
  } else {
      __NOP(); // No operation (Do nothing)
  }
}

```