/* ************************************************************************************************
 * sequence_def.h   definition of API to LED sequence for Mr Blinky 2
 *
 * 2020/10/28       working prototype
 * 2020/11/16       cleaned up sequence transition
 * 2021/12/21       rewrite to drive assembled christmas tree lights
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 *
 ************************************************************************************************** */

#ifndef SEQUENCE_DEF_H
#define SEQUENCE_DEF_H

#define             MIN_BUFF_SIZE           (1+2)                   // add 2 for valid flags
#define             MAX_BUFF_SIZE           (1024+2)                // add 2 for valid flags

#ifdef DO_PERSISTENT
#define             MAX_FILE_SIZE           (MAX_BUFF_SIZE)
#endif      // do persistent

// A sequence is a series of bit-fields that define the state of the power to 8 different channels.
// A bit-field is one bit for each controllable entity (such as a switch channel), bit=0 or bit=1 is abstracted to on and off.
// a channel blinking at 60BPM has to be turned on AND off for one second, 60 times a minute, requiring 120 level changes.
// the transition edge of going ON should occur at a consistently paced point in time relative to other transition edges
//  OFF is probably less important as human eyeball persistence is involved as well,
// but an OFF period may have to be longer to overcome persistence.
//
// Beat                     Beat        an object can be powered on or powered off.  quickly flipping creates a blink illusion.
//                                      A beat occurs at regular intervals, but the action of the output can vary with each beat.
//                                      The abstract language used to specify sequences requires setting a channel on, then off.
//                                      This
//
// BeatsPerMinute           BPM   a sequence blinking at 60 BPM has transitions to ON occuring at every 1/120th of a minute;
//                                  2 periods create one beat, 60 beats per minute must occur at one beat per second
//                                  1 beat per second for 60 beats per minute requires 120 transitions per minute.
// Level                    0 or 1      an abstraction for the value being driving by the platform out a digital port to switch power.
//                          On or Off   an abstraction for saying the "switch 5 is ON", meaning driving a value of 1
//
// LevelPeriod              LP          everything is either on or off, and in either state, is in the state over time
//                                      changes in level occur every LP microseconds, each has a start and an end in LP time
//                                      transitions occur on time boundaries appropriate for the platform
//                                      the start and end of a low or high level can be controlled the sequence definition.
//
// using microseconds, so integer math can be off by truncation of least significant digit and not matter.


// -----------------------------------------------------------------------------------------------------------------
// Mr Blinky2 goes through a series of values written to a power switch, each bit in a value controls a channel.
// A series of values or channel selections over time is called a "sequence".  Both are arrays of bytes.
// -----------------------------------------------------------------------------------------------------------------
typedef unsigned char   SequenceBits_t;
typedef SequenceBits_t *pSequenceBits_t;

typedef SequenceBits_t  SeqChans_t;
typedef pSequenceBits_t pSeqChans_t;

typedef struct sequence_s
{
    pChannels_t         pChans;
    pChannels_t         pCurrChans;

    bool                restore;
    bool                isBurst;

    // 0xFFFFFFFF divided by 1000 divided by 60 divided by 60 divided by 24 is 49 days.
    // set to zero to have a sequence never time out, cycle will advance only by changes to near sensor
    Time_t              millisPerThisCycle;
    Time_t              millisLastCheck;

    Value_t             useCount;
    Value_t             maxUseCount;
    bool                CycleInverted;

    unsigned    int     i;
    unsigned    int     ct;
    unsigned    int     last;
    unsigned    long    BPM;

    Value_t             LP;

    // allow setting to control, at the scale of N CHUNKs, whether a bit on a sequence goes
    //            OFF/ON/OFF(normal, on period = active period) or
    //            ON/OFF/ON (INVERTED, off period = active period)
    Value_t             ActiveChunkPct;                 // (1:CHUNKS)  0 means random from table
    bool                ActiveInverted;                 // false: NORMAL; true: INVERTED
    Value_t             MicrosPerChunkOfLP;             // number of micros needed to count out 1/100 of LP (this BPM*2)

    Value_t             ActiveFirstChunk;              // calculated from config, percentage through LP at which to activate
    Value_t             ActiveLastChunk;               // calculated from config, percentage through LP at which to deactivate
}   Sequence_t, *pSequence_t;

#define             BPM(x)      (x)
#define             BPM_30      (BPM(30))
#define             BPM_60      (BPM(60))
#define             BPM_90      (BPM(90))
#define             BPM_120     (BPM(120))

// memset's actual 2nd parameter is an byte (unsigned char) but type is int
#define             SET_SEQ_ALL(pSeq,val)       memset ((void *) pSeq->pChans, (int) val, ((pSeq->ct+2)*sizeof(SequenceChans_t)))
#define             CLR_SEQ_ALL(pSeq)           SET_SEQ_ALL(pSeq, 0)
#define             SET_SEQ_VALID(pSeq,pos)     { (pSeq)->ct = pos; (pSeq)->pChans[pos] = 'v'; (pSeq)->pChans[pos+1] = 'V'; }
#define             CHK_SEQ_VALID(pSeq,pos)     ((pSeq->pChans[pos] == 'v') && (pSeq->pChans[pos+1] == 'V'))
#define             NULL_PSEQ                   ((pSequence_t) 0)

void                seq_calcTransitionActiveMicros (pSequence_t pSeq);
void                seq_DriveAllChans (Channels_t param_seqBitsThis, Channels_t param_seqLast);
void                seq_ForceAllChansOff (void);

#endif  // sequence definitions