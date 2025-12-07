/************************************************************************/
/*																		*/
/*	main.c	--	ZYBO Base System demonstration	 						*/
/*																		*/
/************************************************************************/
/*	Author: Sam Bobrowicz												*/
/*	Copyright 2014, Digilent Inc.										*/
/************************************************************************/
/*  Module Description: 												*/
/*																		*/
/*		This file contains code for running a demonstration of the		*/
/*		Video output and audio capabilities of the ZYBO.				*/
/*																		*/
/************************************************************************/
/*  Revision History:													*/
/* 																		*/
/*		2/25/2014(SamB): Created										*/
/*																		*/
/************************************************************************/

/* ------------------------------------------------------------ */
/*				Include File Definitions						*/
/* ------------------------------------------------------------ */
#include <stdio.h>
#include <xil_printf.h>
#include <xstatus.h>
#include "xil_types.h"
#include "timer_ps.h"
#include "xparameters.h"
#include "xuartps.h"
#include "audio_fun.h"
#include "xgpio.h"
#include "PmodKYPD.h"

#include "sound_drum.h"
#include "sound_electric_guitar.h"
#include "sound_guitar.h"
#include "sound_humming_song.h"
#include "sound_whale_song.h"
#include "sound_piano.h"

/* ------------------------------------------------------------ */
/*				Global Variables								*/
/* ------------------------------------------------------------ */

#define AUDIO_IIC_BASEADDR XPAR_XIICPS_0_BASEADDR
#define AUDIO_CTRL_BASEADDR XPAR_AXI_I2S_ADI_0_BASEADDR
#define SCU_BASEADDR XPAR_SCUTIMER_BASEADDR
#define UART_BASEADDR XPAR_PS7_UART_1_BASEADDR
#define INPUT_BASEADDR XPAR_AXI_GPIO_0_BASEADDR
#define OUTPUT_LED_BASEADDR XPAR_AXI_GPIO_0_BASEADDR
#define OUTPUT_BASEADDR XPAR_AXI_GPIO_1_BASEADDR
#define INPUT_KYPD_BASEADDR XPAR_AXI_GPIO_1_BASEADDR

XIicPs Iic;
XGpio input, output;
PmodKYPD kypd;

int btnState;
int swState;

#define MAX_SAMPLE 48000000
#define DRUM_MAX   480000
#define SOUND      480000
int LeftAudioData[MAX_SAMPLE];
int RightAudioData[MAX_SAMPLE];

#define LEFT_CHANNEL_ADC_INPUT_VOLUME	0x00
#define RIGHT_CHANNEL_ADC_INPUT_VOLUME	0x01
#define LEFT_CHANNEL_DAC_VOLUME			0x02
#define RIGHT_CHANNEL_DAC_VOLUME		0x03
#define ANALOG_AUDIO_PATH_ADDRESS 		0x04

#define BTN_CHANNEL     2
#define SW_CHANNEL		1
#define LED_CHANNEL		2

#define DEFAULT_KEYTABLE "0FED789C456B123A"

/* ------------------------------------------------------------ */
/*				Procedure Definitions							*/
/* ------------------------------------------------------------ */

int32_t mix_samples(int32_t a, int32_t b)
{
    int32_t sum = a + b;
    if(sum > 2147483647) return 2147483647;
    if(sum < -2147483648) return -2147483648;
    return (int32_t)sum;
}

void keypad_init()
{
    KYPD_begin(&kypd, INPUT_KYPD_BASEADDR);
    KYPD_loadKeyTable(&kypd, (u8*) DEFAULT_KEYTABLE);
    
    xil_printf("Set Column to output\r\n");
    Xil_Out32(kypd.GPIO_addr + 4, 0xF0);
    Xil_Out32(kypd.GPIO_addr, 0x01);
    
    xil_printf("Pmod KYPD demo started.\n");
}

void gpio_initialize()
{
    XGpio_Initialize(&input, INPUT_BASEADDR);
    XGpio_Initialize(&output, OUTPUT_BASEADDR);
    XGpio_Initialize(&output, OUTPUT_LED_BASEADDR);

    XGpio_SetDataDirection(&output, LED_CHANNEL, 0x00000000);
    xil_printf("GPIO initialized\n\r");
}

void audio_initialize()
{
    AudioInitialize(SCU_BASEADDR, AUDIO_IIC_BASEADDR, AUDIO_CTRL_BASEADDR);
    xil_printf("Audio initialized\n\r");
    
    AudioRegSet(&Iic, ANALOG_AUDIO_PATH_ADDRESS, 0b000010000);
    
    Xil_Out32(AUDIO_CTRL_BASEADDR + I2S_RESET_REG, 0b110);
    Xil_Out32(AUDIO_CTRL_BASEADDR + I2S_CTRL_REG,  0b011);
}

int main(void)
{
    xil_printf("\x1B[H");
    xil_printf("\x1B[2J");
    
    // Audio control
    u32 isRecording = 0;
    int isPlaying = 0;
    int isPaused = 0;
    int recordIndex = 0;
    int playIndex = 0;
    int playLoop = 0;

    // Drum Control
    int drumEnabled = 0;
    int drum_index = 0;
    // Sound_Electric
    int Sound_Electric = 0;
    int Sound_Electric_index = 0;
    // Sound Guitar
    int Sound_Guitar = 0;
    int Sound_Guitar_Index = 0;
    //Sound Humming
    int Sound_Humming = 0;
    int Sound_Humming_Index = 0;
    // Sound Piano
    int Sound_Piano = 0;
    int Sound_Piano_Index = 0;
    // Sound Whale
    int Sound_Wave = 0;
    int Sound_Wave_Index = 0;
    // Max sample
    int32_t mixedSample = 0;
  
    // Keypad control
    u16 keystate;
    XStatus status, last_status = KYPD_NO_KEY;
    u8 key, last_key = 'x';
    
    // Timer initialization
    TimerInitialize(SCU_BASEADDR);
    xil_printf("Timer initialized\n\r");
    
    gpio_initialize();
    keypad_init();
    audio_initialize();
    
    xil_printf("\n\r=== Audio Recorder Ready ===\n\r");
    xil_printf("Key 1: Start/Stop Recording\n\r");
    xil_printf("Key 2: Playback (one-shot)\n\r");
    xil_printf("Key 3: Play/Pause (looping)\n\r");
    xil_printf("Key 4: Drum Sound\n\r");
    xil_printf("Key 5: Guitar Sound\n\r");
    xil_printf("Key 6: Electric Guitar\n\r");
    xil_printf("Key 7: Humming Sound\n\r");
    xil_printf("Key 8: Piano Sound\n\r");
    xil_printf("Key 9: Wave Sound\n\r");
    xil_printf("===========================\n\r\n\r");

    static int prev_state = 0;
    
    while(1)
    {
        mixedSample = 0;
        
        // Read switches for volume control
        swState = XGpio_DiscreteRead(&input, SW_CHANNEL);
        
        // Volume control to disable switch volume on every while loop
        if(prev_state != swState)
        {
            if (swState & 0b0100)
            {
                xil_printf("Switch Enable\r\n");
                AudioRegSet(&Iic, LEFT_CHANNEL_DAC_VOLUME,  0b001111001);
                AudioRegSet(&Iic, RIGHT_CHANNEL_DAC_VOLUME, 0b001111001);
            }
        }
        prev_state = swState;

        // ===== KEYPAD HANDLING =====
        keystate = KYPD_getKeyStates(&kypd);
        status = KYPD_getKeyPressed(&kypd, keystate, &key);
        
        if(status == KYPD_SINGLE_KEY && (status != last_status || key != last_key))
        {
            if(key == '1')  // Toggling Record
            {
                if(!isRecording)
                {
                    xil_printf("Recording started...\n\r");
                    isRecording = 1;
                    isPlaying = 0;
                    isPaused = 0;
                    recordIndex = 0;
                    XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0001);
                }
                else
                {
                    isRecording = 0;
                    xil_printf("Recording stopped. Total samples: %d\n\r", recordIndex);
                    XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0000);
                }
                last_key = key;
            }
            else if(key == '2')
            {
                if(recordIndex == 0)
                {
                    xil_printf("Record First\n\r");
                }
                else if(!isRecording)
                {
                    xil_printf("Playback Started (Looping)...\n\r");
                    isPlaying = 1;
                    isPaused = 0;
                    playIndex = 0;
                    playLoop = 1;
                    XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0010);
                }
                else
                {
                    xil_printf("Cannot play: still recording.\n\r");
                }
                last_key = key;
            }
            else if(key == '3') // Toggle Play/Pause (Looping)
            {
                if(recordIndex == 0)
                {
                    xil_printf("no record\n\r");
                }
                else if(!isRecording)
                {
                    if(!isPlaying)
                    {
                        xil_printf("Playback started (looping)...\n\r");
                        isPlaying = 1;
                        isPaused = 0;
                        playLoop = 1;
                        if(playIndex >= recordIndex)
                        {
                            playIndex = 0;
                        }
                        XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0100);
                    }
                    else if(!isPaused)
                    {
                        xil_printf("Playback paused.\n\r");
                        isPaused = 1;
                        XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0000);
                    }
                    else
                    {
                        xil_printf("Playback resumed.\n\r");
                        isPaused = 0;
                        XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0100);
                    }
                }
                else
                {
                    xil_printf("Cannot play: still recording.\n\r");
                }
                last_key = key;
            }
            else if(key == '4')
            {
                if(!drumEnabled)
                {
                    xil_printf("Drum sound ON.\n\r");
                    drumEnabled = 1;
                    drum_index = 0;
                }
                else
                {
                    xil_printf("Drum sound OFF.\n\r");
                    drumEnabled = 0;
                }
                last_key = key;
            }
            else if(key == '5')
            {
                if(!Sound_Guitar)
                {
                    xil_printf("Guitar sound ON.\n\r");
                    Sound_Guitar = 1;
                    Sound_Guitar_Index = 0;
                }
                else
                {
                    xil_printf("Guitar sound OFF.\n\r");
                    Sound_Guitar = 0;
                }
                last_key = key;
            }
            else if(key == '6')
            {
                if(!Sound_Electric)
                {
                    xil_printf("Sound Electric sound ON.\n\r");
                    Sound_Electric = 1;
                    Sound_Electric_index = 0;
                }
                else
                {
                    xil_printf("Sound Electric sound OFF.\n\r");
                    Sound_Electric = 0;
                }
                last_key = key;
            }
            else if(key == '7')
            {
                if(!Sound_Humming)
                {
                    xil_printf("Sound Humming sound ON.\n\r");
                    Sound_Humming = 1;
                    Sound_Humming_Index = 0;
                }
                else
                {
                    xil_printf("Sound Humming sound OFF.\n\r");
                    Sound_Humming = 0;
                }
                last_key = key;
            }
            else if(key == '8')
            {
                if(!Sound_Piano)
                {
                    xil_printf("Piano sound ON.\n\r");
                    Sound_Piano = 1;
                    Sound_Piano_Index = 0;
                }
                else
                {
                    xil_printf("Piano sound OFF.\n\r");
                    Sound_Piano = 0;
                }
                last_key = key;
            }
            else if(key == '9')
            {
                if(!Sound_Wave)
                {
                    xil_printf("Wave sound ON.\n\r");
                    Sound_Wave = 1;
                    Sound_Wave_Index = 0;
                }
                else
                {
                    xil_printf("Wave sound OFF.\n\r");
                    Sound_Wave = 0;
                }
                last_key = key;
            }
            else
            {
                xil_printf("Invalid Key - No Function\r\n");
            }
        }
        
        else if(status == KYPD_MULTI_KEY && status != last_status)
        {
            xil_printf("Error: Multiple Keys Pressed\n");
        }
        
        last_status = status;

        if(drumEnabled)
        {
            mixedSample += sound_drum[drum_index];

            drum_index++;
            if(drum_index >= DRUM_MAX)
                drum_index = 0;
        }
        if(Sound_Guitar)
        {
            mixedSample += sound_guitar[Sound_Guitar_Index];

            Sound_Guitar_Index++;
            if(Sound_Guitar >= SOUND)
                Sound_Guitar_Index = 0;
        }
        if(Sound_Electric)
        {
            mixedSample += sound_electric_guitar[Sound_Electric_index];

            Sound_Electric_index++;
            if(Sound_Electric >= SOUND)
                Sound_Electric_index = 0;
        }
        if(Sound_Humming)
        {
            mixedSample += sound_humming_song[Sound_Humming_Index];

            Sound_Humming_Index++;
            if(Sound_Humming >= SOUND)
                Sound_Humming_Index = 0;
        }
        if(Sound_Piano)
        {
            mixedSample += sound_piano[Sound_Piano_Index];

            Sound_Piano_Index++;
            if(Sound_Piano >= SOUND)
                Sound_Piano_Index = 0;
        }
        if(Sound_Wave)
        {
            mixedSample += sound_whale_song[Sound_Wave_Index];

            Sound_Wave_Index++;
            if(Sound_Wave >= SOUND)
                Sound_Wave_Index = 0;
        }

        // ===== RECORDING LOGIC =====
        if(isRecording)
        {
            if(recordIndex < MAX_SAMPLE)
            {
                LeftAudioData[recordIndex]  = I2SFifoRead(AUDIO_CTRL_BASEADDR);
                RightAudioData[recordIndex] = I2SFifoRead(AUDIO_CTRL_BASEADDR);
                recordIndex++;
            }
            else
            {
                xil_printf("Memory full!\n\r");
                isRecording = 0;
                // XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0000);
            }
        }
        
        // ===== PLAYBACK LOGIC =====
        if(isPlaying && !isPaused)
        {
            mixedSample += LeftAudioData[playIndex];
            mixedSample += RightAudioData[playIndex];
            playIndex++;

            if(playIndex >= recordIndex)
            {
                if(playLoop == 0)
                {
                    xil_printf("Playback Finished");
                    isPlaying = 0;
                    playIndex = 0;
                    // XGpio_DiscreteWrite(&output, LED_CHANNEL, 0b0000); 
                }
                else
                {
                    playIndex = 0;
                }
            }
        }
        I2SFifoWrite(AUDIO_CTRL_BASEADDR, mix_samples(mixedSample, 0));
        I2SFifoWrite(AUDIO_CTRL_BASEADDR, mix_samples(mixedSample, 0));
    }
    return 0;
}