# Exercise 1: Waking Up the Microcontroller (HAL_Init)

Every journey in the world of STM32 microcontrollers begins with a single instruction: `HAL_Init()`. In this first exercise, we will prepare the minimum structure for our `main.c` file and understand exactly what happens when the chip powers on.

## 1. The Goal
To create the entry point of our application and configure the core system before we turn on any pins or set up communication ports.


# Exercise 2: The Heartbeat of the MCU (SystemClock_Config)

Just like a human needs a heartbeat to function, a microcontroller needs a Clock signal. This signal synchronizes every single operation inside the chip, from reading memory to toggling a pin. 

In this exercise, we will configure the **RCC (Reset and Clock Control)** module to set our system's speed.

## 1. The Clock Tree: Where does the pulse come from?
The STM32F401RE can get its clock source from a few different places:
* **HSI (High-Speed Internal):** An internal 16 MHz RC oscillator. It is built directly into the silicon.
* **HSE (High-Speed External):** An external crystal oscillator (usually 8 MHz) soldered onto the board. It is much more precise than the HSI.
* **PLL (Phase-Locked Loop):** A hardware multiplier that can take the HSI or HSE and boost it up to **84 MHz** (the maximum speed for our F401RE).

---

## 2. The "Trick" (Default State)
Here is a secret that many beginners miss: **When you power on the STM32, it does NOT wait for your code to tell it how fast to go.** For safety reasons, the hardware is hardwired to automatically boot up using the **HSI at 16 MHz**. 


# Exercise 3: Communicating with the World (UART2_Init)

Now that our microcontroller has a heartbeat, it is time to give it a voice. We will configure **UART2**. On the NUCLEO-F401RE board, UART2 is special because it is physically connected to the ST-LINK debugger on the board, which acts as a Virtual COM Port on your PC. 

This means we can send messages directly to a serial terminal (like PuTTY or Tera Term) using just the standard USB cable.

## 1. Do not fear the Handler (`UART_HandleTypeDef`)
When you declare `UART_HandleTypeDef huart2;`, you are creating a "Handler". For beginners, looking at the definition of this structure can be intimidating because it contains dozens of variables (pointers, locks, error codes, and states).

**The Secret:** You do not need to configure all of them! 

Think of the Handler as a large filing cabinet. We only need to fill out the very first folder called `Init` and`Instance` . The HAL library will automatically manage the rest of the folders (like keeping track of whether the UART is currently busy receiving a message) behind the scenes.

---

## 2. The Code: High-Level Initialization
We will configure the bare minimum required to establish a standard serial connection: **115200 baud rate, 8 data bits, no parity, and 1 stop bit (8N1)**.

## 3. How do we start?

Now, to do this, we’ll need to use the dedicated handler to initialise the UART communication. Let’s look in the Drivers folder. These drivers show us what’s available for use. We’ll look for the one named stm32f4xx_hal_uart.h, where we’ll look for `UART_HandleTypeDef`. First, we’ll need to find the aforementioned Instance and init. 

As you can see, the base address register is required, which is difficult to verify, as we would have to search through each of the registers and modify them bit by bit, but in our case we will use the libraries provided by STM32, which are specific to each board. To do this, we will look in Drivers\CMSIS\Device\ST\STM32F4xx\Include\system_stm32f401xe.h, the corresponding macros; we will look for the comment `‘Peripheral_declaration’` and, as can be seen there, each of the peripherals is listed with the adresse Base; in our case, we will be working with USART2.

Now that we know the value of our instance, we’ll move on to initialising it properly. Now, take a quick look at the `UART_InitTypeDef`; as you can see, these are standard values. A quick tip: the macros are listed in the comments – look for the most suitable ones and use them. Also, remember that the baud rate is a 32-bit value, so there isn’t a reference macro for it; the default value in this code is 115200. If you’ve changed it, enter the appropriate value. One last tip: if you don’t understand what it means, and you see that it doesn’t match the requirements for our goal, then it isn’t that important.

If you find it too difficult, there’s a folder of answers.

# Exercise 4: Connecting the Wires (The MSP Layer)

In the previous exercise, we configured the UART logic (baud rate, data bits, etc.). However, if you run that code, nothing will come out of the USB cable. Why? Because the internal UART peripheral is not physically connected to the outside world yet.

This is where the **MSP (MCU Specific Package)** comes in.



## 1. What is the MSP?
The ST HAL (Hardware Abstraction Layer) is designed to be highly portable. The logic for a UART is the same whether you use an STM32F4, an L4, or a G0. 

However, the **physical pins** and **clock routing** are unique to every single chip. The MSP acts as the bridge between the generic HAL and your specific silicon.

* **HAL Layer:** "I want to send 8 bits at 115200 baud."
* **MSP Layer:** "To do that on this specific F401RE chip, you need to turn on Clock A and route the signal through Pin PA2 and PA3."

---

## 2. The "Hidden" Callbacks
The beauty (and confusion) of the HAL is that **you never call the MSP functions yourself**. 
They are declared with a `__weak` attribute inside the ST library. When you define them in your code, the HAL automatically finds them and calls them at the exact right moment.

1. `HAL_Init()` automatically calls `HAL_MspInit()` in line 179.
2. `HAL_UART_Init()` automatically calls `HAL_UART_MspInit()` in line 398.

---

## Challenge 1: Global Hardware Setup (`HAL_MspInit`)

This function configures the lowest-level ARM Cortex-M4 features, specifically how the processor handles system exceptions (faults) and interrupts.

Create a new file called `msp.c` (or add this to `main.c`) and declare the following function. Follow the steps inside to complete it:

```c
void HAL_MspInit(void) {
    /* YOUR CODE GOES HERE */
}
```

Steps to complete HAL_MspInit:

Set the Priority Grouping: The ARM Cortex-M processor needs to know how to split preempt priority and subpriority. Use the function HAL_NVIC_SetPriorityGrouping() and pass the macro NVIC_PRIORITYGROUP_4 as the argument.

Enable System Exceptions: By default, advanced processor faults are disabled. You need to enable Usage Fault, Memory Fault, and Bus Fault. To do this, modify the System Handler Control and State Register (SCB->SHCSR).

Clue: You need to set bits 16, 17, and 18 to 1. You can do this by shifting the hexadecimal value 0x7 to the left by 16 bits.

Configure Exception Priorities: Use the HAL_NVIC_SetPriority() function to assign the highest priority (Priority 0, Subpriority 0) to the three faults you just enabled.

Clue: The IRQ names you need are MemoryManagement_IRQn, BusFault_IRQn, and UsageFault_IRQn.

## Challenge 2: Peripheral Hardware Setup (HAL_UART_MspInit)

This function is automatically called by HAL_UART_Init() behind the scenes. It gives power to the specific UART peripheral, configures the physical pins, and sets up its specific interrupt.

Declare this function right below HAL_MspInit:

Steps to complete HAL_UART_MspInit:
Turn on the Clocks: The silicon for the UART and the GPIO port are turned off to save power. Enable the clock for USART2 and GPIOA using their respective __HAL_RCC_..._CLK_ENABLE() macros.

Configure Pin PA2 (TX): * Set gpio_uart.Pin to Pin 2.

Set its Mode to Alternate Function Push-Pull (GPIO_MODE_AF_PP).

Set Pull to Pull-Up (GPIO_PULLUP).

Set Speed to Low (GPIO_SPEED_FREQ_LOW).

Set the Alternate Function routing to AF7 (GPIO_AF7_USART2).

Apply these settings using HAL_GPIO_Init(GPIOA, &gpio_uart).

Configure Pin PA3 (RX): * Now, simply change the Pin parameter in your structure to Pin 3 and call HAL_GPIO_Init(GPIOA, &gpio_uart) again.

Configure the NVIC for UART2: We want the UART to be able to trigger interrupts later on.

Enable the interrupt using HAL_NVIC_EnableIRQ() for USART2_IRQn.

Set its priority using HAL_NVIC_SetPriority(). Set it to the lowest possible priority: Priority 15, Subpriority 0.

# Exercise 5: The System Heartbeat (SysTick)

We have configured our clocks, initialized our UART, and routed our physical pins. However, if you try to use a function like `HAL_Delay(1000)` right now, your microcontroller will freeze completely. 

Why? Because the STM32 has lost track of time. To fix this, we need to handle the **SysTick**.

## 1. What is a "Tick"?
Inside the ARM Cortex-M4 processor, there is a dedicated 24-bit hardware timer called the **SysTick**. 

When we called `HAL_Init()` in Exercise 1, it automatically configured this hardware timer to count down from a specific value and trigger an interrupt exactly **once every millisecond**. 

Each time this interrupt fires, it is considered one **"Tick"**. The HAL library relies on a global variable (usually called `uwTick`) that counts these ticks to measure time. Without this tick, functions that rely on timeouts or delays will wait forever in an infinite loop.

---

## 2. The Missing Link
Even though `HAL_Init()` configured the timer to fire the interrupt, the hardware needs to know *what to do* when the interrupt happens. The CPU will automatically look for a function named `SysTick_Handler`.

Because we are doing a manual setup, this function is currently missing or empty. Your challenge is to build it.

---

## Challenge: Implement the SysTick Handler

There is a new file called `it.c` (IT stands for Interrupts). This is where we will put all our hardware interrupt routines to keep our `main.c` clean. 

Declare the following function and use the clues below to complete it:

```c


void SysTick_Handler(void) {
    /* YOUR CODE GOES HERE */
}

Here is the content for your final exercise. It is formatted in Markdown and structured as a challenge, exactly like the previous one. It clearly explains the concept of the "Tick" before guiding the student to write the code.

Markdown
# Exercise 5: The System Heartbeat (SysTick)

We have configured our clocks, initialized our UART, and routed our physical pins. However, if you try to use a function like `HAL_Delay(1000)` right now, your microcontroller will freeze completely. 

Why? Because the STM32 has lost track of time. To fix this, we need to handle the **SysTick**.

## 1. What is a "Tick"?
Inside the ARM Cortex-M4 processor, there is a dedicated 24-bit hardware timer called the **SysTick**. 

When we called `HAL_Init()` in Exercise 1, it automatically configured this hardware timer to count down from a specific value and trigger an interrupt exactly **once every millisecond**. 

Each time this interrupt fires, it is considered one **"Tick"**. The HAL library relies on a global variable (usually called `uwTick`) that counts these ticks to measure time. Without this tick, functions that rely on timeouts or delays will wait forever in an infinite loop.

---

## 2. The Missing Link
Even though `HAL_Init()` configured the timer to fire the interrupt, the hardware needs to know *what to do* when the interrupt happens. The CPU will automatically look for a function named `SysTick_Handler`.

Because we are doing a manual setup, this function is currently missing or empty. Your challenge is to build it.

---

## Challenge: Implement the SysTick Handler

Create a new file called `stm32f4xx_it.c` (IT stands for Interrupts). This is where we will put all our hardware interrupt routines to keep our `main.c` clean. 

Declare the following function and use the clues below to complete it:

```c
#include "stm32f4xx_hal.h"

void SysTick_Handler(void) {
    /* YOUR CODE GOES HERE */
}

```
Steps to complete SysTick_Handler:
Increment the Time: First, you need to tell the HAL library that 1 millisecond has passed. The HAL provides a specific function that simply adds +1 to the global uwTick variable.

Clue: Look for a HAL function named HAL_IncTick().

Handle the Callback (Optional but highly recommended): The HAL library has a built-in manager for the SysTick that allows you to trigger custom events (callbacks) every millisecond without writing logic directly inside this hardware interrupt.

Clue: You must call the master handler provided by ST for the SysTick. Look for a function named HAL_SYSTICK_IRQHandler().