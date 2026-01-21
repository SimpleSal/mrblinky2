/* ************************************************************************************************
 * sequence_my.h    definition of sequences for Mr. Blinky 2
 *
 * 2020/10/28       working prototype
 * 2020/11/16       cleaned up sequence transition
 * 2021/12/21       rewrite to drive assembled christmas tree lights
 * 2021/12/28       solid working version except percentages not there yet
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 * 2022/11/28       sequences for slower song in 2022, prepare for reference sequential style in S-S-S.
 * 2022/12/06       Matched sequences to "christmas coming around" for repeat looping
 *
 ************************************************************************************************** */

#ifndef SEQUENCE_MY_H
#define SEQUENCE_MY_H


#define BPM_FAST    60
#define BPM_MEDIUM  60
#define BPM_SLOW    30
#define BPM_HALF    BPM_SLOW
#define BPM_FULL    BPM_FAST

#define myBPM(bpm)   (bpm)

// #define PATTERNS_CHRISTMAS_2021
#define PATTERNS_CHRISTMAS_2022

Sequence_t          genSeq_Random;
Sequence_t          genSeq_RandomDim30;
Sequence_t          genSeq_RandomDim15;
Sequence_t          genSeq_RandomDim5;
Sequence_t          genSeq_Hold;

SequenceBits_t      genSeq_RandomChans[MAX_BUFF_SIZE];
SequenceBits_t      genSeq_HoldChans[MIN_BUFF_SIZE];

#ifdef PATTERNS_CHRISTMAS_2021
// ------------------------------------------------------------------------------------------------
// arrays of bits get transformed here into bytes containing channel settings that occur over time
// ------------------------------------------------------------------------------------------------
Sequence_t          mySeq_2021_Intro;
Sequence_t          mySeq_2021_Boom;
Sequence_t          mySeq_2021_Tale;
Sequence_t          mySeq_2021_Magic;
Sequence_t          mySeq_2021_Burst;
Sequence_t          mySeq_2021_NotReal;

// Tale and Hold use other sequence's channel bit array but configure their own BPM or whatever
SequenceBits_t      mySeq_2021_IntroChans[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2021_BoomChans[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2021_MagicChans[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2021_BurstChans[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2021_NotRealChans[MAX_BUFF_SIZE];

pSequence_t         myCycle[] =
                    {
                        &mySeq_2021_Intro,          // 10
                        &mySeq_2021_Boom,           // 10
                        &mySeq_2021_Tale,           // 05
                        &mySeq_2021_Magic,          // 05       30
                        &mySeq_2021_NotReal,        // 10
                        &genSeq_Random,             // 20       60
                        &mySeq_2021_Boom,           // 10
                        &mySeq_2021_Tale,           // 05
                        &mySeq_2021_Magic,          // 05       30
                        &genSeq_RandomDim15,        // 20
                        &genSeq_RandomDim5          // 20
                    };

// this is an optical trick useful in initialization values of channels in sequences,
// the trick is simply that the two underscores are the same width as the names defined
#define __   (chanx)

#define DM   (chan1)
#define SM   (chan2)
#define a1   (chan3)
#define a2   (chan4)
#define a3   (chan5)
#define b1   (chan6)
#define b2   (chan7)
#define b3   (chan8)

#endif  // of PATTERNS_CHRISTMAS_2021

#ifdef PATTERNS_CHRISTMAS_2022
// ------------------------------------------------------------------------------------------------
// arrays of bits get transformed here into bytes containing channel settings that occur over time
// ------------------------------------------------------------------------------------------------
Sequence_t          mySeq_2022_ItsX_Intro;
Sequence_t          mySeq_2022_ItsX_Verse;
Sequence_t          mySeq_2022_ItsX_Vers3;
Sequence_t          mySeq_2022_ItsX_Peace;
Sequence_t          mySeq_2022_ItsX_Outro;

Sequence_t          mySeq_2022_Hold;

SequenceBits_t      mySeq_2022_ItsXChans_Intro[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2022_ItsXChans_Verse[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2022_ItsXChans_Vers3[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2022_ItsXChans_Peace[MAX_BUFF_SIZE];
SequenceBits_t      mySeq_2022_ItsXChans_Outro[MAX_BUFF_SIZE];

SequenceBits_t      mySeq_2022_HoldChans[MAX_BUFF_SIZE];

pSequence_t         myCycle[] =
                    {
                       &mySeq_2022_ItsX_Intro,
                       &mySeq_2022_ItsX_Verse,
                       &mySeq_2022_ItsX_Peace,
                       &mySeq_2022_ItsX_Vers3,
                       &mySeq_2022_ItsX_Peace,
                       &mySeq_2022_ItsX_Vers3,
                       &mySeq_2022_ItsX_Peace,
                       &mySeq_2022_ItsX_Outro
                    };

// this is an optical trick useful in initialization values of channels in sequences,
// the trick is simply that the two underscores are the same width as the names defined
#define __   (chanx)

#define GR   (chan7)
#define RD   (chan8)
#define W1   (chan4)
#define W2   (chan5)
#define W3   (chan6)
#define C1   (chan1)
#define C2   (chan2)
#define C3   (chan3)

#endif  // of PATTERNS_CHRISTMAS_2022

typedef pChannels_t pChans_t;

#define             MYCYCLE_CT (sizeof(myCycle)/(sizeof(pSequence_t)))

// please reference this variable directly and completely regardless of anything done around it
volatile unsigned int        myCurrentSeq;

// loops that add N bytes will overflow halfway mark after writing at most N bytes
#define HALF_BUFF   (MAX_BUFF_SIZE/2)

// for now, control the time the Burst sequence runs by controlling the number of bytes in the sequence
#define BURST_LEN   (MAX_BUFF_SIZE/4)

// general-purpose counter to not overflow buffer; have to set to zero and then check for overflow in loop
unsigned int        count_thisgroup;

#define SETBITS(x) { *pChans = (x); pChans++; count++; count_thisgroup++;}
#define  setBitsOneBeat(b)  SETBITS(b); SETBITS(chan_chan_none)
#define  setBitsOneLP(b)    SETBITS(b)


#ifdef DO_SENSORS
#define DO_SENSORS_MY
#define DO_SENSORS_DEBUG_MY

// permanent variables tracking the state of sensors from previous check and analysis
bool    myPrev_ActiveNear;
bool    myPrev_ActiveFar;
#endif

// ------------------------------------------------------------------------------------------------
// the functions that are "public" to MyBlinky, which really means MyBlinky has references to them.
// ------------------------------------------------------------------------------------------------
pSequence_t     mySeq_MrB_SetMyData (void);
pSequence_t     mySeq_MrB_MyNearSensorAnalyze (pSequence_t pSeq, bool SensorIsActiveNow, bool SensorWasActiveBefore);

void            mySeq_MrB_ResetSeq (pSequence_t pSeq);
void            mySeq_MrB_RestoreSeq (pSequence_t pSeq);

// ------------------------------------------------------------------------------------------------
// Time begins at "LastCheck", after PerThisCycle millis go by, the cycle will advance.
// ------------------------------------------------------------------------------------------------
void   myCycle_BeginSequence (pSequence_t pSeq)
{   // learn the time we started whether or not there is an age limit on the cycle's sequence
    pSeq->millisLastCheck = CHIPCT_MILLIS;
}   // myCycle_BeginSequence

// ------------------------------------------------------------------------------------------------
// which of sequences in the cycle should we start with?  Time begins and current sequence begins.
// ------------------------------------------------------------------------------------------------
unsigned int  myCycle_SetCurrSeq (void)
{
    return (0);
}   // myCycle_SetCurrSeq

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void   mySeq_DupCycle (pSequence_t pSource, pSequence_t pDest)
{
    pDest->pChans                   = pSource->pChans;
    pDest->pCurrChans               = pSource->pCurrChans;
    pDest->ct                       = pSource->ct;
    pDest->restore                  = pSource->restore;
    pDest->isBurst                  = pSource->isBurst;
    pDest->millisLastCheck          = pSource->millisLastCheck;
    pDest->millisPerThisCycle       = pSource->millisPerThisCycle;
    pDest->i                        = pSource->i;
    pDest->useCount                 = pSource->useCount;
    pDest->maxUseCount              = pSource->maxUseCount;
    pDest->CycleInverted            = pSource->CycleInverted;
    pDest->last                     = pSource->last;
    pDest->BPM                      = pSource->BPM;
    pDest->LP                       = pSource->LP;
    pDest->ActiveChunkPct           = pSource->ActiveChunkPct;
    pDest->ActiveInverted           = pSource->ActiveInverted;
    pDest->MicrosPerChunkOfLP       = pSource->MicrosPerChunkOfLP;
    pDest->ActiveFirstChunk         = pSource->ActiveFirstChunk;
    pDest->ActiveLastChunk          = pSource->ActiveLastChunk;
}   // mySeq_DupCycle


// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
#ifdef PATTERNS_CHRISTMAS_2021
void mySeq_2021_SetIntro (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2021_IntroChans[0];
    mySeq_2021_Intro.pChans = pChans;

    // 25 beats at 50 beats a minute is 30 seconds, so 8 beats at 50 beats a minute is 10 seconds
    // can put as many beats as you want, seconds timer is going to stop this sequence
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | __ | __);
    setBitsOneLP (__ | a2 | a3 | __ | b2 | b3 | __ | __);
    setBitsOneLP (a1 | __ | a3 | b1 | __ | b3 | SM | __);
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | __ | DM);
    setBitsOneLP (__ | a2 | a3 | __ | b2 | b3 | __ | __);
    setBitsOneLP (a1 | __ | a3 | b1 | __ | b3 | SM | __);
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | __ | __);
    setBitsOneLP (__ | a2 | a3 | __ | b2 | b3 | __ | __);
    setBitsOneLP (a1 | __ | a3 | b1 | __ | b3 | SM | DM);
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | __ | __);
    setBitsOneLP (__ | a2 | a3 | __ | b2 | b3 | __ | __);
    setBitsOneLP (a1 | __ | a3 | b1 | __ | b3 | SM | DM);

    SET_SEQ_VALID (( (pSequence_t)&mySeq_2021_Intro), count);

    mySeq_2021_Intro.BPM                 = myBPM(BPM_SLOW);
    mySeq_2021_Intro.ActiveChunkPct      = 50;
    mySeq_2021_Intro.restore             = false;
    mySeq_2021_Intro.isBurst             = false;

    mySeq_2021_Intro.CycleInverted       = false;
    mySeq_2021_Intro.ActiveInverted      = false;
    mySeq_2021_Intro.useCount            = 0;
    mySeq_2021_Intro.maxUseCount         = 0;        // use every cycle

    mySeq_2021_Intro.millisPerThisCycle  = SECONDS_TO_MILLIS(10);

    myCycle_BeginSequence (&mySeq_2021_Intro);

    mySeq_MrB_ResetSeq (&mySeq_2021_Intro);
}   // mySeq_2021_SetIntro

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void mySeq_2021_SetBoom (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2021_BoomChans[0];
    mySeq_2021_Boom.pChans = pChans;

    count_thisgroup = 0;
    while (count_thisgroup < 1)
    {
        setBitsOneLP (SM | __ | a1 | a2 | a3 | __ | __ | __)
        setBitsOneLP (SM | DM | a1 | a2 | a3 | __ | __ | __)
        setBitsOneLP (__ | __ | a1 | a2 | a3 | __ | __ | __)
        setBitsOneLP (__ | DM | __ | __ | __ | b1 | b2 | b3)
        setBitsOneLP (SM | __ | __ | __ | __ | b1 | b2 | b3)
        setBitsOneLP (SM | DM | __ | __ | __ | b1 | b2 | b3)
    }   // for

    SET_SEQ_VALID (((pSequence_t)(&mySeq_2021_Boom)), count);

    mySeq_2021_Boom.BPM                  = myBPM(BPM_FAST);
    mySeq_2021_Boom.ActiveChunkPct       = 50;
    mySeq_2021_Boom.restore              = false;
    mySeq_2021_Boom.isBurst              = false;

    mySeq_2021_Boom.CycleInverted        = true;
    mySeq_2021_Boom.ActiveInverted       = false;
    mySeq_2021_Boom.useCount             = 0;
    mySeq_2021_Boom.maxUseCount          = 0;        // use every cycle

    mySeq_2021_Boom.millisPerThisCycle   = SECONDS_TO_MILLIS(10);

    myCycle_BeginSequence (&mySeq_2021_Boom);

    mySeq_MrB_ResetSeq (&mySeq_2021_Boom);

}   // mySeq_2021_SetBoom

// ------------------------------------------------------------------------------------------------
// example showing sharing the same pattern but setting sequence parameters separately.
// ------------------------------------------------------------------------------------------------
void mySeq_2021_SetMagicInHat (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2021_MagicChans[0];
    mySeq_2021_Magic.pChans = pChans;

    // 25 beats at 50 beats a minute is 30 seconds, so 8 beats at 50 beats a minute is 10 seconds
    // 75 beats at 150 beats a minute is 30 seconds, so 50 beats at 150 beats a minute is 10 seconds
    count_thisgroup = 0;
    while (count_thisgroup < 40)
    {
        setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | SM | __);
        setBitsOneLP (__ | __ | a3 | __ | b2 | b3 | __ | DM);
        setBitsOneLP (a1 | a2 | __ | b1 | __ | b3 | SM | __);
        setBitsOneLP (__ | __ | a3 | __ | b2 | __ | __ | DM);
        setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | SM | __);
        setBitsOneLP (__ | __ | a3 | __ | b2 | b3 | __ | DM);
        setBitsOneLP (a1 | a2 | __ | b1 | __ | b3 | SM | __);
        setBitsOneLP (__ | __ | a3 | __ | b2 | __ | __ | DM);
    }   // while

    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | SM | DM);
    setBitsOneLP (__ | __ | a3 | __ | b2 | b3 | __ | __);
    setBitsOneLP (a1 | a2 | __ | b1 | __ | b3 | SM | DM);
    setBitsOneLP (__ | __ | a3 | __ | b2 | __ | __ | __);
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | SM | DM);
    setBitsOneLP (__ | __ | a3 | __ | b2 | b3 | SM | DM);
    setBitsOneLP (a1 | a2 | __ | b1 | __ | b3 | SM | __);
    setBitsOneLP (__ | __ | a3 | __ | b2 | __ | SM | DM);
    setBitsOneLP (a1 | a2 | __ | b1 | b2 | __ | SM | DM);
    setBitsOneLP (__ | __ | __ | b1 | b2 | b3 | SM | DM);

    SET_SEQ_VALID (((pSequence_t)(&mySeq_2021_Magic)), count);

    mySeq_2021_Magic.BPM                 = myBPM(BPM_FAST);
    mySeq_2021_Magic.ActiveChunkPct      = 75;
    mySeq_2021_Magic.restore             = false;
    mySeq_2021_Magic.isBurst             = false;

    mySeq_2021_Magic.CycleInverted       = true;
    mySeq_2021_Magic.ActiveInverted      = false;
    mySeq_2021_Magic.useCount            = 0;
    mySeq_2021_Magic.maxUseCount         = 0;        // use every cycle

    mySeq_2021_Magic.millisPerThisCycle  = SECONDS_TO_MILLIS(10);

    myCycle_BeginSequence (&mySeq_2021_Magic);

    mySeq_MrB_ResetSeq (&mySeq_2021_Magic);
}   // mySeq_2021_SetMagicInHat

// ------------------------------------------------------------------------------------------------
// example showing sharing the same pattern but setting sequence parameters separately.
// ------------------------------------------------------------------------------------------------
void mySeq_2021_SetBurst (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2021_BurstChans[0];
    mySeq_2021_Burst.pChans = pChans;

    // 75 beats at 150 beats a minute is 30 seconds, so 50 beats at 150 beats a minute is 10 seconds
    //   so a one-second burst would only have 10 LPs, so have MrBlinky take over system and blast this out
    setBitsOneLP (a1 | __ | a3 | b1 | __ | __ | SM | DM);
    setBitsOneLP (__ | __ | a3 | b1 | __ | b3 | SM | DM);
    setBitsOneLP (a1 | a2 | __ | __ | b2 | __ | SM | DM);
    setBitsOneLP (a1 | __ | __ | __ | __ | b3 | SM | DM);
    setBitsOneLP (__ | a2 | __ | __ | b2 | b3 | SM | DM);
    setBitsOneLP (a1 | __ | a3 | b1 | __ | __ | SM | DM);
    setBitsOneLP (__ | __ | a3 | b1 | __ | b3 | SM | DM);
    setBitsOneLP (a1 | a2 | __ | __ | b2 | __ | SM | DM);
    setBitsOneLP (a1 | __ | __ | __ | __ | b3 | SM | DM);
    setBitsOneLP (__ | a2 | __ | __ | b2 | b3 | SM | DM);

    SET_SEQ_VALID (((pSequence_t)(&mySeq_2021_Burst)), count);

    mySeq_2021_Burst.BPM                 = myBPM(BPM_FAST);
    mySeq_2021_Burst.ActiveChunkPct      = 50;
    mySeq_2021_Burst.restore             = false;
    mySeq_2021_Burst.isBurst             = false;           // don't just flash and go back, in use as a sequence

    mySeq_2021_Burst.CycleInverted       = false;
    mySeq_2021_Burst.ActiveInverted      = false;
    mySeq_2021_Burst.useCount            = 0;
    mySeq_2021_Burst.maxUseCount         = 0;        // use every cycle

    mySeq_2021_Burst.millisPerThisCycle  = 600;          // sub-second can be directly set

    myCycle_BeginSequence (&mySeq_2021_Burst);

    mySeq_MrB_ResetSeq (&mySeq_2021_Burst);
}   // mySeq_2021_SetBurst

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void mySeq_2021_SetNotReal (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2021_NotRealChans[0];
    mySeq_2021_NotReal.pChans = pChans;

    count_thisgroup = 0;
    while (count_thisgroup < 1)
    {
        setBitsOneLP (SM | DM | a1 | a2 | a3 | b1 | b2 | b3)
        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __)
        setBitsOneLP (SM | DM | a1 | a2 | a3 | b1 | b2 | b3)
        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __)
        setBitsOneLP (SM | DM | a1 | a2 | a3 | b1 | b2 | b3)
        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __)
    }   // file

    SET_SEQ_VALID (((pSequence_t)(&mySeq_2021_NotReal)), count);

    mySeq_2021_NotReal.BPM               = myBPM(BPM_MEDIUM);
    mySeq_2021_NotReal.ActiveChunkPct    = 100;
    mySeq_2021_NotReal.restore           = false;
    mySeq_2021_NotReal.isBurst           = false;

    mySeq_2021_NotReal.CycleInverted     = true;
    mySeq_2021_NotReal.ActiveInverted    = false;
    mySeq_2021_NotReal.useCount          = 0;
    mySeq_2021_NotReal.maxUseCount       = 0;        // use every cycle

    mySeq_2021_NotReal.millisPerThisCycle  = SECONDS_TO_MILLIS(5);

    myCycle_BeginSequence (&mySeq_2021_NotReal);

    mySeq_MrB_ResetSeq (&mySeq_2021_NotReal);
}   // mySeq_2021_SetNotReal
3

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void mySeq_2021_SetTale (void)
{
    mySeq_DupCycle (&mySeq_2021_Intro, &mySeq_2021_Tale);
    mySeq_2021_Tale.BPM = myBPM(BPM_MEDIUM);
    mySeq_2021_Tale.millisPerThisCycle   = SECONDS_TO_MILLIS(5);
    mySeq_2021_Tale.CycleInverted        = false;
    myCycle_BeginSequence (&mySeq_2021_Tale);
    mySeq_MrB_ResetSeq (&mySeq_2021_Tale);
}   // mySeq_2021_SetTale

#endif  // of PATTERNS_CHRISTMAS_2021

// ------------------------------------------------------------------------------------------

#ifdef PATTERNS_CHRISTMAS_2022

//---------------------------------------------------------------------------------------------
void mySeq_2022_SetItsX_Intro (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2022_ItsXChans_Intro[0];
    mySeq_2022_ItsX_Intro.pChans = pChans;

    while (count < 100)
    {
        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);

        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | GR | __);

        setBitsOneLP (__ | __ | __ | __ | __ | __ | GR | __);
        setBitsOneLP (__ | __ | __ | __ | C2 | __ | __ | RD);

        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | __ | GR | __);

        setBitsOneLP (__ | __ | __ | __ | __ | __ | GR | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);

        setBitsOneLP (__ | W2 | __ | __ | __ | __ | __ | __);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);

        setBitsOneLP (W1 | __ | __ | C1 | __ | __ | __ | RD);
        setBitsOneLP (W1 | W2 | __ | __ | C2 | __ | GR | __);

        setBitsOneLP (__ | W2 | W3 | __ | __ | C3 | GR | RD);
        setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | GR | RD);       // 8 beats 8 seconds

        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);

        setBitsOneLP (__ | W2 | __ | __ | __ | __ | __ | __);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | GR | __);

        setBitsOneLP (W1 | __ | __ | __ | __ | __ | GR | __);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | __ | RD);

        setBitsOneLP (__ | __ | W3 | __ | __ | __ | __ | RD);
        setBitsOneLP (__ | __ | W3 | __ | C2 | __ | GR | __);

        setBitsOneLP (W1 | W2 | __ | __ | __ | __ | GR | RD);
        setBitsOneLP (W1 | W2 | __ | C1 | __ | C3 | __ | RD);

        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);
        setBitsOneLP (__ | __ | __ | __ | C2 | C3 | __ | RD);

        setBitsOneLP (W1 | __ | __ | C1 | __ | __ | __ | RD);
        setBitsOneLP (W1 | W2 | __ | __ | C2 | __ | GR | __);

        setBitsOneLP (__ | W2 | W3 | __ | __ | C3 | GR | RD);
        setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | GR | RD);       // 8 beats 8 seconds



        setBitsOneLP (W1 | __ | W3 | __ | __ | __ | GR | RD);
        setBitsOneLP (W1 | W2 | W3 | C1 | C2 | __ | GR | RD);

        setBitsOneLP (__ | W2 | __ | C1 | C2 | __ | __ | RD);
        setBitsOneLP (__ | __ | W3 | __ | __ | __ | __ | RD);

        setBitsOneLP (W1 | __ | W3 | __ | C2 | __ | GR | __);
        setBitsOneLP (W1 | W2 | __ | __ | C2 | __ | GR | __);

        setBitsOneLP (__ | W2 | __ | __ | __ | __ | GR | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | RD);

        setBitsOneLP (W1 | __ | W3 | C1 | C2 | __ | GR | __);
        setBitsOneLP (W1 | W2 | __ | __ | C2 | C3 | __ | RD);

        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // 6 beat 6 seconds total 22 seconds, 22 beats, 44 LPs
    }   // while

    SET_SEQ_VALID (( (pSequence_t)&mySeq_2022_ItsX_Intro), count);

    // 60 bpm is 1 beat per 1000ms, which is 1000ms per beat.  that puts the LP at 500ms.
    // when a channel is active in an LP (before any invert) it will be active for 25% of that LP.
    // this results, with an LP of 500ms, in any LP with a channel active for that LP,
    // the channel will be active for 500/4 or 125ms.  If not active, not active for full LP.
    mySeq_2022_ItsX_Intro.BPM                 = myBPM(BPM_60);
    mySeq_2022_ItsX_Intro.ActiveChunkPct      = 25;
    mySeq_2022_ItsX_Intro.restore             = false;
    mySeq_2022_ItsX_Intro.isBurst             = false;

    mySeq_2022_ItsX_Intro.CycleInverted       = false;
    mySeq_2022_ItsX_Intro.ActiveInverted      = false;
    mySeq_2022_ItsX_Intro.useCount            = 0;
    mySeq_2022_ItsX_Intro.maxUseCount         = 0;        // use every cycle

    mySeq_2022_ItsX_Intro.millisPerThisCycle  = SECONDS_TO_MILLIS(22);

    myCycle_BeginSequence (&mySeq_2022_ItsX_Intro);

    mySeq_MrB_ResetSeq (&mySeq_2022_ItsX_Intro);
}   // mySeq_2022_SetItsX_Intro

//---------------------------------------------------------------------------------------------
void mySeq_2022_SetItsX_Verse (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2022_ItsXChans_Verse[0];
    mySeq_2022_ItsX_Verse.pChans = pChans;

    while (count < 128)
    {
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
    }   // while

    SET_SEQ_VALID (( (pSequence_t)&mySeq_2022_ItsX_Verse), count);

    mySeq_2022_ItsX_Verse.BPM                 = myBPM(BPM_60);
    mySeq_2022_ItsX_Verse.ActiveChunkPct      = 25;
    mySeq_2022_ItsX_Verse.restore             = false;
    mySeq_2022_ItsX_Verse.isBurst             = false;

    mySeq_2022_ItsX_Verse.CycleInverted       = false;
    mySeq_2022_ItsX_Verse.ActiveInverted      = true;
    mySeq_2022_ItsX_Verse.useCount            = 0;
    mySeq_2022_ItsX_Verse.maxUseCount         = 0;        // use every cycle

    mySeq_2022_ItsX_Verse.millisPerThisCycle  = SECONDS_TO_MILLIS(34);

    myCycle_BeginSequence (&mySeq_2022_ItsX_Verse);

    mySeq_MrB_ResetSeq (&mySeq_2022_ItsX_Verse);
}   // mySeq_2022_SetItsX_Verse

//---------------------------------------------------------------------------------------------
void mySeq_2022_SetItsX_Vers3 (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2022_ItsXChans_Vers3[0];
    mySeq_2022_ItsX_Vers3.pChans = pChans;

    while (count < 128)
    {
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
    }   // while

    SET_SEQ_VALID (( (pSequence_t)&mySeq_2022_ItsX_Vers3), count);

    mySeq_2022_ItsX_Vers3.BPM                 = myBPM(BPM_60);
    mySeq_2022_ItsX_Vers3.ActiveChunkPct      = 25;
    mySeq_2022_ItsX_Vers3.restore             = false;
    mySeq_2022_ItsX_Vers3.isBurst             = false;

    mySeq_2022_ItsX_Vers3.CycleInverted       = false;
    mySeq_2022_ItsX_Vers3.ActiveInverted      = true;
    mySeq_2022_ItsX_Vers3.useCount            = 0;
    mySeq_2022_ItsX_Vers3.maxUseCount         = 0;        // use every cycle

    mySeq_2022_ItsX_Vers3.millisPerThisCycle  = SECONDS_TO_MILLIS(32);

    myCycle_BeginSequence (&mySeq_2022_ItsX_Vers3);

    mySeq_MrB_ResetSeq (&mySeq_2022_ItsX_Vers3);
}   // mySeq_2022_SetItsX_Vers3

//---------------------------------------------------------------------------------------------
void mySeq_2022_SetItsX_Peace (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2022_ItsXChans_Peace[0];
    mySeq_2022_ItsX_Peace.pChans = pChans;

    while (count < 128)
    {
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
        setBitsOneLP (W1 | __ | __ | C1 | C2 | __ | GR | __);
        setBitsOneLP (__ | W2 | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | __ | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | __ | __ | RD);
        setBitsOneLP (W1 | __ | __ | __ | C2 | C3 | __ | RD);
        setBitsOneLP (__ | W2 | __ | C1 | __ | C3 | __ | RD);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | __);
        setBitsOneLP (__ | __ | W3 | C1 | C2 | C3 | GR | RD);
    }   // while

    SET_SEQ_VALID (( (pSequence_t)&mySeq_2022_ItsX_Peace), count);

    mySeq_2022_ItsX_Peace.BPM                 = myBPM(BPM_60);
    mySeq_2022_ItsX_Peace.ActiveChunkPct      = 25;
    mySeq_2022_ItsX_Peace.restore             = false;
    mySeq_2022_ItsX_Peace.isBurst             = false;

    mySeq_2022_ItsX_Peace.CycleInverted       = false;
    mySeq_2022_ItsX_Peace.ActiveInverted      = false;
    mySeq_2022_ItsX_Peace.useCount            = 0;
    mySeq_2022_ItsX_Peace.maxUseCount         = 0;        // use every cycle

    mySeq_2022_ItsX_Peace.millisPerThisCycle  = SECONDS_TO_MILLIS(22);

    myCycle_BeginSequence (&mySeq_2022_ItsX_Peace);

    mySeq_MrB_ResetSeq (&mySeq_2022_ItsX_Peace);
}   // mySeq_2022_SetItsX_Peace

//---------------------------------------------------------------------------------------------
void mySeq_2022_SetItsX_Outro (void)
{
    mySeq_DupCycle (&mySeq_2022_ItsX_Intro, &mySeq_2022_ItsX_Outro);
    mySeq_2022_ItsX_Outro.BPM = mySeq_2022_ItsX_Intro.BPM;
    mySeq_2022_ItsX_Outro.millisPerThisCycle   = SECONDS_TO_MILLIS(34);
    mySeq_2022_ItsX_Outro.CycleInverted        = false;
    mySeq_2022_ItsX_Outro.ActiveInverted       = true;
    myCycle_BeginSequence (&mySeq_2022_ItsX_Outro);
    mySeq_MrB_ResetSeq (&mySeq_2022_ItsX_Outro);
}   // mySeq_2022_SetItsX_Outro

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void mySeq_2022_SetHold (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 0;
    pChans = &mySeq_2022_HoldChans[0];
    mySeq_2022_Hold.pChans = pChans;

    setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // beat
    setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | RD | GR);
    setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // beat
    setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | RD | GR);
    setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // beat
    setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | RD | GR);
    setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // beat
    setBitsOneLP (W1 | W2 | W3 | C1 | C2 | C3 | RD | GR);
    setBitsOneLP (__ | __ | __ | __ | __ | __ | __ | __);   // beat

    SET_SEQ_VALID (((pSequence_t)(&mySeq_2022_Hold)), count);

    mySeq_2022_Hold.BPM                  = myBPM(BPM_60);
    mySeq_2022_Hold.ActiveChunkPct       = 50;
    mySeq_2022_Hold.restore              = false;
    mySeq_2022_Hold.isBurst              = false;

    mySeq_2022_Hold.CycleInverted        = false;
    mySeq_2022_Hold.ActiveInverted       = true;
    mySeq_2022_Hold.useCount             = 0;
    mySeq_2022_Hold.maxUseCount          = 1;        // use only before first cycle

    mySeq_2022_Hold.millisPerThisCycle   = SECONDS_TO_MILLIS(10);

    myCycle_BeginSequence (&mySeq_2022_Hold);

    mySeq_MrB_ResetSeq (&mySeq_2022_Hold);

}   // mySeq_2022_SetHold

#endif  // of PATTERNS_CHRISTMAS_2022

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void genSeq_SetHold (void)
{
    unsigned int    count;
    pChans_t        pChans;

    count = 1;
    pChans = &genSeq_HoldChans[0];
    genSeq_Hold.pChans = pChans;

    setBitsOneLP (chan_all)

    SET_SEQ_VALID (((pSequence_t)(&genSeq_Hold)), count);

    genSeq_Hold.BPM                  = myBPM(BPM_FAST);
    genSeq_Hold.ActiveChunkPct       = 66;
    genSeq_Hold.restore              = false;
    genSeq_Hold.isBurst              = false;

    genSeq_Hold.CycleInverted        = false;
    genSeq_Hold.ActiveInverted       = false;
    genSeq_Hold.useCount             = 0;
    genSeq_Hold.maxUseCount          = 0;

    genSeq_Hold.millisPerThisCycle   = 0;        // force wait for trigger before preceding

    myCycle_BeginSequence (&genSeq_Hold);

    mySeq_MrB_ResetSeq (&genSeq_Hold);

}   // genSeq_SetHold

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void genSeq_SetRandomDim30 (void)
{
    mySeq_DupCycle (&genSeq_Random, &genSeq_RandomDim30);
    genSeq_RandomDim30.BPM = myBPM(BPM_MEDIUM);
    genSeq_RandomDim30.CycleInverted       = false;
    genSeq_RandomDim30.ActiveChunkPct      = 30;
    myCycle_BeginSequence (&genSeq_RandomDim30);
    mySeq_MrB_ResetSeq (&genSeq_RandomDim30);
}   // genSeq_SetRandomDim30

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void genSeq_SetRandomDim15 (void)
{
    mySeq_DupCycle (&genSeq_Random, &genSeq_RandomDim15);
    genSeq_RandomDim15.BPM = myBPM(BPM_MEDIUM);
    genSeq_RandomDim15.CycleInverted       = false;
    genSeq_RandomDim15.ActiveChunkPct      = 20;
    myCycle_BeginSequence (&genSeq_RandomDim15);
    mySeq_MrB_ResetSeq (&genSeq_RandomDim15);
}   // genSeq_SetRandomDim15

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void genSeq_SetRandomDim5 (void)
{
    mySeq_DupCycle (&genSeq_Random, &genSeq_RandomDim5);
    genSeq_RandomDim5.BPM = myBPM(BPM_SLOW);
    genSeq_RandomDim5.CycleInverted       = false;
    genSeq_RandomDim5.ActiveChunkPct      = 10;
    myCycle_BeginSequence (&genSeq_RandomDim5);
    mySeq_MrB_ResetSeq (&genSeq_RandomDim5);
}   // genSeq_SetRandomDim5

// ------------------------------------------------------------------------------------------------
//
// ------------------------------------------------------------------------------------------------
void genSeq_SetRandom (void)
{
    unsigned int    count;
    pChans_t        pChans;
    Value_t         temp;

    count = 0;
    pChans = &genSeq_RandomChans[0];
    genSeq_Random.pChans = pChans;

    while (count < HALF_BUFF)
    {
        temp = Random_Next ();      // a number from 25 to 75

        // need an 8-bit number
        temp = (temp*3) | temp;     // not an add (temp*4) but a bitwise or

        SETBITS(temp);
        SETBITS(~temp);
    }   // for

    SET_SEQ_VALID (((pSequence_t)(&genSeq_Random)), count);

    genSeq_Random.BPM                 = myBPM(BPM_SLOW);
    genSeq_Random.ActiveChunkPct      = 20;  // with inversion, means off 20% of the time
    genSeq_Random.restore             = false;
    genSeq_Random.isBurst             = false;

    genSeq_Random.CycleInverted       = true;
    genSeq_Random.ActiveInverted      = false;
    genSeq_Random.useCount            = 0;
    genSeq_Random.maxUseCount          = 0;           // use every cycle

    genSeq_Random.millisPerThisCycle  = SECONDS_TO_MILLIS(20);

    myCycle_BeginSequence (&genSeq_Random);

    mySeq_MrB_ResetSeq (&genSeq_Random);
}   // genSeq_SetRandom

// ------------------------------------------------------------------------------------------------
pSequence_t    mySeq_MrB_SetMyData (void)
{
#ifdef PATTERNS_CHRISTMAS_2021
    mySeq_2021_SetBurst ();      // 1 second at any time

    mySeq_2021_SetIntro ();      // 10 secs   (duplicated by other sequences, set must precede)

    mySeq_2021_SetBoom ();       // 10 secs
    mySeq_2021_SetTale ();       // 10 secs
    mySeq_2021_SetMagicInHat (); // 10 secs
    mySeq_2021_SetNotReal ();    // 10 secs

    genSeq_SetRandom ();
    genSeq_SetRandomDim30 ();
    genSeq_SetRandomDim15 ();
    genSeq_SetRandomDim5 ();
    genSeq_SetHold ();       // all one mostly with only exit due to sensor trigger, one time.

    myCurrentSeq = myCycle_SetCurrSeq ();

    return (myCycle[myCurrentSeq]);
#endif  // of PATTERNS_CHRISTMAS_2021

#ifdef PATTERNS_CHRISTMAS_2022
    mySeq_2022_SetItsX_Intro ();
    mySeq_2022_SetItsX_Verse ();
    mySeq_2022_SetItsX_Vers3 ();
    mySeq_2022_SetItsX_Peace ();
    mySeq_2022_SetItsX_Outro ();

    mySeq_2022_SetHold ();

    myCurrentSeq = myCycle_SetCurrSeq ();

    return (myCycle[myCurrentSeq]);
#endif  // of PATTERNS_CHRISTMAS_2022
}   // mySeq_MrB_SetMyData

// ------------------------------------------------------------------------------------------------
void    mySeq_MrB_ResetSeq (pSequence_t pSeq)
{
    // integer rounding here changes 6-digit result's LS digit by 1
    // LP is the period needed between level state changes to create a BPM of X.
    pSeq->LP = (MICROS_PER_MINUTE / (pSeq->BPM*2));

    pSeq->i             = 0;
    pSeq->pCurrChans    = pSeq->pChans;

    pSeq->last          = ~(*pSeq->pCurrChans);

    seq_calcTransitionActiveMicros (pSeq);
}   // mySeq_MrB_ResetSeq

// ------------------------------------------------------------------------------------------------
void    mySeq_MrB_RestoreSeq (pSequence_t pSeq)
{
    // integer rounding here changes 6-digit result's LS digit by 1
    // LP is the period needed between level state changes to create a BPM of X.
    pSeq->LP = (MICROS_PER_MINUTE / (pSeq->BPM*2));

    pSeq->last          = ~(*pSeq->pCurrChans);

    seq_calcTransitionActiveMicros (pSeq);
}   // mySeq_MrB_RestoreSeq


#ifdef DO_SENSORS
// ------------------------------------------------------------------------------------------------
void    mySetSensorData (void)
{
    // believe that sensors are inactive so first realtime read will compare to inactive state
    myPrev_ActiveNear = false;
    myPrev_ActiveFar = false;
}

// ------------------------------------------------------------------------------------------------
        // triggers: change to on (start Burst), remain on (repeat Burst), change to off (exit)
        // trick to do repeated Burst: make code think previous value of the sensor was off (forced off from on)
        // state returns to normal after Burst, if forced off now becomes true off, we've already cleaned it up.
            // current state is on, sensor active, cause Burst, cycles will rotate on return to off (real or forced)
            // oh yeah, force the next timed check of the sensors to think that the last (this) check found it off.
            // the way the constellation driver knows to Burst is that the pSeq data structure has "Burst" set to true.
// ------------------------------------------------------------------------------------------------
pSequence_t    mySeq_MrB_MyNearSensorAnalyze (pSequence_t pSeq, bool SensorIsActiveNow, bool SensorWasActiveBefore)
{
    bool        DoCycle;

    DoCycle = false;

    // when this is the initialization call to the analysis routine, do what you want, but set up pSeq.
    // DoCycle has to advance the cycle, so make it wrap around to the first defined sequence on init.
    if (pSeq == NULL)
    {
        myCurrentSeq = MYCYCLE_CT-1;
        pSeq = myCycle[myCurrentSeq];
        DoCycle = true;
    }

    if (SensorIsActiveNow != SensorWasActiveBefore)
    {   // something changed, what is the information we want?  did we change from off to on, or, on to off?
        if (!SensorWasActiveBefore)
        {   // sensor was not active, changed, must be active now, wait for to go inactive before cycling
            DoCycle = false;        // could see the off-on transition as time to burst
        }
        else
        {   // sensor was active before, changed, must be inactive now, cycle through known sequences
            DoCycle = true;
        }
    }   // near changed state
    else
    {
        // sensor didn't change but MrBlinky makes the call into the analyze routine
        // because millisPerThisCycle != 0, MrBlinky let user decide based on private reasons.
        // the timing of the decision opportunity is on a multiple of sensor read period
        if (pSeq->millisPerThisCycle > 0)
        {
            // once we have waited long enough on this cycle, do whatever we do to cycle the sequences
            // on the init call, lastcheck was set to zero when the data structures were initialized
            if (calcMillisSince (pSeq->millisLastCheck) >= pSeq->millisPerThisCycle)
            {
#ifdef DO_DEBUG_CYCLING
        Serial.write ('!');
#endif
                DoCycle = true;
            }
            else
            {
                DoCycle = false;
            }
        }   // user wants to check on time
    }   // sensors did not change

#ifdef DO_DEBUG_CYCLING_CLOCKS
        Serial.write('@');
        show32bits ((unsigned long) pSeq);
        Serial.write('@');
        show32bits ((unsigned long) pSeq->millisLastCheck);
        Serial.write('@');
        show32bits ((unsigned long) pSeq->millisPerThisCycle);
        Serial.write('@');
        show32bits ((unsigned long) calcMillisSince (pSeq->millisLastCheck));
        Serial.write('@');
        newline_emit();
#endif

    // whether driven by sensor delta or timeout or matrix glitches, cycle is cycle.
    if (DoCycle)
    {
        pSeq->useCount++;

        pSeq = NULL;
        while (pSeq == NULL)
        {
            myCurrentSeq++;
            if (myCurrentSeq >= MYCYCLE_CT)
                myCurrentSeq = 0;
            pSeq = myCycle[myCurrentSeq];
            if (pSeq->maxUseCount != 0)
            {
                if (pSeq->useCount > pSeq->maxUseCount)
                {   // reached the limit this time, better not have every sequence go inactive, or will loop here
                    pSeq = NULL;
                }
            }   // have a limit on number of uses
        }

        // whether or not we are tracking millis, new sequence within cycle starts now
        myCycle_BeginSequence (pSeq);

        // we know the length of this cycle, and it is zero
        if (pSeq->CycleInverted)
        {
            pSeq->ActiveInverted = ((pSeq->useCount & 1) != 0);
        }
    }
    else
    {
        pSeq = NULL;        // we have no change to suggest
    }

    return (pSeq);
}   // mySeq_MrB_MyNearSensorAnalyze

#endif  // do sensors

#endif  // include file
