/* ************************************************************************************************
 * sequence_rw.h    definition (input via serial or flash) for Mr Blinky 2
 *
 * 2020/10/28       working prototype
 * 2021/12/21       cleaned up placeholder file
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 *
 ************************************************************************************************** */

#ifndef SEQUENCE_RW_H
#define SEQUENCE_RW_H

#ifdef DO_PERSISTENT

#include <DueFlashStorage.h>
DueFlashStorage     dueFlashStorage;

byte               *pFlash;

// ------------------------------------------------------------------------------------------------
void readFlash (pSequence_t pChans)
{
    pFlash = dueFlashStorage.readAddress(0);
    if (pFlash)
    {
        if ((pFlash[0] != 'v') || (pFlash[1] != 'V'))
        {
            SET_SEQ_ALL (pChans, 'b');
        }
        else
        {
            memcpy ((void *) pChans->sequence, pFlash, MAX_SEQSIZE);  // read all bytes from flash to sequence, See Arduino for read of flash constants
            if (!isContentValid (pChans))
            {
                SET_SEQ_ALL (pChans, 'Z');
            }
        }
    }
    else
    {
        SET_SEQ_ALL (pChans, 'B');
    }
}   // readFlash

// ------------------------------------------------------------------------------------------------
void readSequence (pSequence_t pChans, unsigned int try_ct)
{
    while (try_ct > 0)
    {
        CLR_SEQ_ALL (pChans);

        serial_ct = Serial.readBytesUntil('!', pChans->sequence, MAX_SEQSIZE(pChans));

        if (serial_ct == 0)
        {
            delay (500);
            Serial.write ('x');
            try_ct--;
            continue;
        }

        if (serial_ct >= MAX_SEQSIZE(pChans))              // too long
        {
            figure something out here
            serial_ct = 3;
        }

        try_ct = 0;
    }   // while

#define ECHO_READ
#ifdef ECHO_READ
    A = Serial.write (pChans->sequence, serial_ct);

    if (A == serial_ct)
    {
        Serial.write ('!');
    }
    Serial.write ('\n');
    Serial.write ('\r');
#endif
}   // readSequence
#endif

// ------------------------------------------------------------------------------------------------
bool serialUserBreak (unsigned int try_ct)
{
    int serial_ct;
    unsigned char localBuffer[5];

    while (try_ct > 0)
    {
        serial_ct = Serial.readBytesUntil('!', localBuffer, 5);

        if (serial_ct == 0)
        {
            delay (500);
            Serial.write (':');
            try_ct--;
        }
        else
        {
            break;
        }
    }   // while

    if (try_ct == 0)
    {
        Serial.write ('e');
        Serial.write ('e');
    }
    else
    {
        Serial.write ('O');
        Serial.write ('K');
    }

    Serial.write ('!');
    Serial.write ('\n');
    Serial.write ('\r');

    return (true);
}   // serialUserBreak

#endif  // SEQUENCE_RW_H
