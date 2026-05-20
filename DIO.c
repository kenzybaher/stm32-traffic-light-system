#include "Std_Types.h"
#include "Macros.h"
#include "DIO.h"

/* GPIO base addresses */
#define GPIOA_BASE 0x40020000UL
#define GPIOB_BASE 0x40020400UL
#define GPIOC_BASE 0x40020800UL
#define GPIOD_BASE 0x40020C00UL
#define GPIOE_BASE 0x40021000UL
#define GPIOH_BASE 0x40021C00UL

/* register offsets */
#define MODER_OFFSET   0x00
#define OTYPER_OFFSET  0x04
#define OSPEEDR_OFFSET 0x08
#define PUPDR_OFFSET   0x0C
#define IDR_OFFSET     0x10
#define ODR_OFFSET     0x14
#define BSRR_OFFSET    0x18

/* register access */
#define GPIO_MODER(port)   (*((volatile uint32*)(port + MODER_OFFSET)))
#define GPIO_OTYPER(port)  (*((volatile uint32*)(port + OTYPER_OFFSET)))
#define GPIO_OSPEEDR(port) (*((volatile uint32*)(port + OSPEEDR_OFFSET)))
#define GPIO_PUPDR(port)   (*((volatile uint32*)(port + PUPDR_OFFSET)))
#define GPIO_IDR(port)     (*((volatile uint32*)(port + IDR_OFFSET)))
#define GPIO_ODR(port)     (*((volatile uint32*)(port + ODR_OFFSET)))
#define GPIO_BSRR(port)    (*((volatile uint32*)(port + BSRR_OFFSET)))

/*---------------------------------------------------*/
uint32 GetPortAddress(uint8 port)
{
switch(port)
{
case PORT_A: return GPIOA_BASE;
case PORT_B: return GPIOB_BASE;
case PORT_C: return GPIOC_BASE;
case PORT_D: return GPIOD_BASE;
case PORT_E: return GPIOE_BASE;
case PORT_H: return GPIOH_BASE;
}
return GPIOA_BASE;
}

/*---------------------------------------------------*/
void ApplyDir(uint8 portName, uint8 pinNumber , uint8 pinDir)
{
uint32 port = GetPortAddress(portName);

if(pinDir == DIR_INPUT)
{
CLR_BIT(GPIO_MODER(port), pinNumber*2);
CLR_BIT(GPIO_MODER(port), pinNumber*2 + 1);
}
else if(pinDir == DIR_OUTPUT)
{
    SET_BIT(GPIO_MODER(port), pinNumber*2);
}
else if(pinDir == DIR_AF)
{
    SET_BIT(GPIO_MODER(port), pinNumber*2 + 1);
}
else if(pinDir == DIR_ANALOG)
{
    SET_BIT(GPIO_MODER(port), pinNumber*2);
    SET_BIT(GPIO_MODER(port), pinNumber*2 + 1);
}


}

/*---------------------------------------------------*/
void SetOutputType(uint8 portName, uint8 pinNumber , Dio_OutputType outputType)
{
uint32 port = GetPortAddress(portName);


if(outputType == OUT_PP)
{
    CLR_BIT(GPIO_OTYPER(port), pinNumber);
}
else if(outputType == OUT_OD)
{
    SET_BIT(GPIO_OTYPER(port), pinNumber);
}


}

/*---------------------------------------------------*/
void SetOutputSpeed(uint8 portName, uint8 pinNumber , Dio_OutputSpeed pinSpeed)
{
uint32 port = GetPortAddress(portName);


CLR_BIT(GPIO_OSPEEDR(port), pinNumber*2);
CLR_BIT(GPIO_OSPEEDR(port), pinNumber*2 + 1);

if(pinSpeed == MED_SPEED)
{
    SET_BIT(GPIO_OSPEEDR(port), pinNumber*2);
}
else if(pinSpeed == HIGH_SPEED)
{
    SET_BIT(GPIO_OSPEEDR(port), pinNumber*2 + 1);
}
else if(pinSpeed == VHIGH_SPEED)
{
    SET_BIT(GPIO_OSPEEDR(port), pinNumber*2);
    SET_BIT(GPIO_OSPEEDR(port), pinNumber*2 + 1);
}


}

/*---------------------------------------------------*/
void SetInputType(uint8 portName, uint8 pinNumber, Dio_InputType inputType)
{
uint32 port = GetPortAddress(portName);


CLR_BIT(GPIO_PUPDR(port), pinNumber*2);
CLR_BIT(GPIO_PUPDR(port), pinNumber*2 + 1);

if(inputType == IN_PU)
{
    SET_BIT(GPIO_PUPDR(port), pinNumber*2);
}
else if(inputType == IN_PD)
{
    SET_BIT(GPIO_PUPDR(port), pinNumber*2 + 1);
}
else if(inputType == IN_RES)
{
    SET_BIT(GPIO_PUPDR(port), pinNumber*2);
    SET_BIT(GPIO_PUPDR(port), pinNumber*2 + 1);
}


}

/*---------------------------------------------------*/
uint8 Dio_ReadChannel(uint8 Port, Dio_ChannelType ChannelId)
{
uint32 port = GetPortAddress(Port);
return GET_BIT(GPIO_IDR(port), ChannelId);
}

/*---------------------------------------------------*/
void Dio_WriteChannel(uint8 PortId, Dio_ChannelType ChannelId, Dio_PortLevelType Level)
{
uint32 port = GetPortAddress(PortId);


if(Level == STD_HIGH)
{
    SET_BIT(GPIO_BSRR(port), ChannelId);
}
else
{
    SET_BIT(GPIO_BSRR(port), ChannelId + 16);
}


}

/*---------------------------------------------------*/
void Dio_FlipChannel(uint8 PortId, Dio_ChannelType ChannelId)
{
uint32 port = GetPortAddress(PortId);
TOG_BIT(GPIO_ODR(port), ChannelId);
}

/*---------------------------------------------------*/
void Port_Init(const Port_ConfigType ConfigPtr[])
{
uint8 i = 0;


while(ConfigPtr[i].pinNumber <= 15)
{
    uint8 port = ConfigPtr[i].portName;
    uint8 pin  = ConfigPtr[i].pinNumber;

    ApplyDir(port, pin, ConfigPtr[i].pinDirection);

    if(ConfigPtr[i].pinDirection == DIR_OUTPUT ||
       ConfigPtr[i].pinDirection == DIR_AF ||
       ConfigPtr[i].pinDirection == DIR_ANALOG)
    {
        SetOutputType(port, pin, ConfigPtr[i].outputType);
        SetOutputSpeed(port, pin, ConfigPtr[i].outputSpeed);
    }

    SetInputType(port, pin, ConfigPtr[i].inputType);

    i++;
}


}
