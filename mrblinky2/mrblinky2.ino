/* ************************************************************************************************
 * mrblinky2.ino     main source file for Mr. Blinky 2.
 *
 * Update to 2020:  Mr. Blinky software for Mr. Blinky 2 platform.
 * Update to 2022:  configurable beats per minute, duty cycle per beat, sequences of beats
 *
 * 2020/10/28       working prototype
 * 2020/11/02       todo list added
 * 2020/11/16       cleaned up sequence transition
 * 2021/12/20       reorganize specific algorithms into generic algorithms: moving average, tracking
 * 2021/12/21       rewrite to drive assembled christmas tree lights: jitter, duration
 * 2021/12/28       solid working version except percentages not there yet
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 *
 **************************************************************************************************
 * todo:
 * - file transfer via serial
 * - file transfer via usb
 * - file features: name sequences, allow "on_sensor run sequence"
        // future build switches
        // #define DO_PERSISTENT
 * - add things to the todo list
 ************************************************************************************************** */

// =============================================================================================
// root of definitions driving the compilation and content
// =============================================================================================
// ------------------------------------------------------------------------------------------------
// select the build for the PLATFORM_xxxx hardware configuration of channels and sensors.
// the path to the platform is external to the builder, meaning: the include path is a compiler param.
// ------------------------------------------------------------------------------------------------
#define PLATFORM_MR_BLINKY2
#include "channels.h"
#include "sensors.h"

#define  CHIPCT_MICROS  ((Time_t) micros ())
#define  CHIPCT_MILLIS  ((Time_t) millis ())

// =============================================================================================
// ------------------------------------------------------------------------------------------------
// this fundamental data type forces all manipulation to processor-sized unsigned integers
// data types and other abstractions such as words to refer to time rather than numbers.
// ------------------------------------------------------------------------------------------------
typedef unsigned long   unsigned32_t;

typedef unsigned32_t    Time_t;
typedef unsigned32_t    Value_t;

#define             MICROS_PER_MILLI        (1000)
#define             MILLIS_PER_SECOND       (1000)
#define             MICROS_PER_SECOND       (MICROS_PER_MILLI * MILLIS_PER_SECOND)
#define             MICROS_PER_MINUTE       (60 * MICROS_PER_SECOND)

#define             SECONDS_TO_MILLIS(x)    (x*MILLIS_PER_SECOND)


// ------------------------------------------------------------------------------------------------
#include "random_funcs.h"

// ------------------------------------------------------------------------------------------------
// now abstract that with data structure and #defines to manage channels and sensors on a platform
// ------------------------------------------------------------------------------------------------
#include "sequence_def.h"

// =============================================================================================
// ------------------------------------------------------------------------------------------------
// control the content of the build: at the most abstract, features variously in or out for a reason.
// ------------------------------------------------------------------------------------------------
#define             DO_SENSORS
#define             DO_SERIAL

// #define  DO_DEBUG_MA
#define  DO_DEBUG_CYCLING
// #define  DO_DEBUG_CYCLING_CLOCKS
// #define  DO_SERIAL_DEBUG_SEQBITS
// #define  DO_TRACK_API

// ------------------------------------------------------------------------------------------------
// control the content of the build: data and algorithms for sensors, generally and specifically
// Different algoritms can be triggered by the near or the far sensor, flip requires build.
// the concept of "near" and "far" is simply an 2-sensor construct for ascribinging reactions.
// ------------------------------------------------------------------------------------------------
#ifdef DO_SENSORS
// a "do" is required before a sensor can be defined as "active"
#define             DO_SENSORS_IR
// #define             DO_SENSORS_DB

// define active or present instances on board: don't define more than 2, one near one far.
// This is the place to choose IR/DB assignment to near or far, platform controls actual pins.
#define             ACTIVE_SENSORS_IR_NEAR
// #define             ACTIVE_SENSORS_IR_FAR
// #define             ACTIVE_SENSORS_DB_NEAR
// #define             ACTIVE_SENSORS_DB_FAR

// Different activity can be attributed to the near or the far sensor, flip requires build.
#ifdef ACTIVE_SENSORS_IR_NEAR
#define             SENSOR_PIN_NEAR         SENSOR_PIN_IR
#define             SENSOR_PIN_FAR          SENSOR_PIN_DB
#else
#define             SENSOR_PIN_NEAR         SENSOR_PIN_DB
#define             SENSOR_PIN_FAR          SENSOR_PIN_IR
#endif  // active sensors IR near

// ------------------------------------------------------------------------------------------------
// control the content of the build: data and algorithms specific to the IR device on the platform
// ------------------------------------------------------------------------------------------------
// ----------------------------------------------------
#ifdef DO_SENSORS_IR
// this is sensor-specific (at the product view, not at the instance view)
#define     MILLIS_PER_SAMPLE_IR    (100)

// number of samples since last transitioned from inactive to active, not range of values of sensor
#define default_UpperMax_IR     (2)
#define default_UpperBand_IR    (1)
#define default_LowerBand_IR    (1)
#define default_LowerMin_IR     (0)

#define     MICROS_PER_SAMPLE_IR    (MILLIS_PER_SAMPLE_IR * MICROS_PER_MILLI)
#else
#define     MILLIS_PER_SAMPLE_IR    (100)
#define     MICROS_PER_SAMPLE_IR    (MILLIS_PER_SAMPLE_IR * MICROS_PER_MILLI)
#endif      // do sensors_IR

// ------------------------------------------------------------------------------------------------
// control the content of the build: data and algorithms specific to the DB device on the platform
// ------------------------------------------------------------------------------------------------
#ifdef DO_SENSORS_DB
// this is sensor-specific (at the product view, not at the instance view)
#define     MILLIS_PER_SAMPLE_DB    (100)
#define     MICROS_PER_SAMPLE_DB    (MILLIS_PER_SAMPLE_DB * MICROS_PER_MILLI)

// number of samples since zero, not range of values of sensor
#define default_UpperMax_DB     (3)
#define default_UpperBand_DB    (2)
#define default_LowerBand_DB    (1)
#define default_LowerMin_DB     (0)

#else
#define     MILLIS_PER_SAMPLE_DB    (50)
#define     MICROS_PER_SAMPLE_DB    (MILLIS_PER_SAMPLE_DB * MICROS_PER_MILLI)
#endif      // do sensors_DB
#endif      // do sensors

// ------------------------------------------------------------------------------------------------
// control the content of the build: data and algorithms to use the serial port library for debug
// ------------------------------------------------------------------------------------------------
#ifdef DO_SERIAL
#define             DO_SERIAL_DEBUG
#endif      // do serial

// ------------------------------------------------------------------------------------------------
// control the content of the build: data and algorithms specific to the value capture API.
// tracking for debug uses moving averages data structures and calculations
// ------------------------------------------------------------------------------------------------
#ifdef  DO_TRACK_API
#define             TRACK_LP                ((MAWhich_t)(0x80000000))
#define             TRACK_IR_MILLIS         ((MAWhich_t)(0x40000000))
#define             TRACK_DB_MILLIS         ((MAWhich_t)(0x20000000))
#define             TRACK_MICROS            ((MAWhich_t)(0x10000000))
#define             TRACK_CLEARBITS         (~(TRACK_LP | TRACK_IR_MILLIS | TRACK_DB_MILLIS | TRACK_MICROS))

//#define             DO_TRACK_API_SEQ
//#define             DO_TRACK_API_SENSOR

//#define             DO_TRACK_LP
#ifdef DO_TRACK_LP
//#define             DO_TRACK_LP_SEQ
//#define             DO_TRACK_LP_SENSOR
#endif  // do track_LP

//#define             DO_TRACK_IR_MILLIS
//#define             DO_TRACK_DB_MILLIS
#endif      // do Track_api

// =============================================================================================
// ------------------------------------------------------------------------------------------------
// control the content of the build: at the lowest abstraction, with knowledge of specific debug "stuff".
// ------------------------------------------------------------------------------------------------
#ifdef DO_SERIAL_DEBUG
// #define             DO_SERIAL_DEBUG_DEBOUNCE

// #define             DO_DEBUG_TIME_LOOP

#ifdef DO_SERIAL_DEBUG_DEBOUNCE
// #define DUMP_SAMPLE_CTS
#define DUMP_BITS
// #define DUMP_STATE
#endif      // do serial_debug_debounce

#ifdef DO_SENSORS_IR
#define             DO_SERIAL_DEBUG_SENSORS
#endif      // do sensors_ir

#ifdef DO_SENSORS_DB
#define             DO_SERIAL_DEBUG_SENSORS
#endif      // do sensors_db

// #define             DO_DEBUG_TIME
#endif      // serial debug

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// TBD placeholder: add capture of sequence or instructions from the serial port
// ------------------------------------------------------------------------------------------------
#include "sequence_rw.h"

/// =============================================================================================
// ------------------------------------------------------------------------------------------------
// Definition and allocation of objects local to the program
// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
#ifdef DO_SENSORS

typedef struct Ranges_s
{
    Value_t     upper_max;
    Value_t     upper_bnd;
    Value_t     lower_bnd;
    Value_t     lower_min;
} Ranges_t, *pRanges_t;

Value_t          lastNearValue;
Value_t          lastFarValue;

#ifdef DO_SENSORS_IR
Ranges_t rangeIR    = { default_UpperMax_IR, default_UpperBand_IR,
                        default_LowerBand_IR, default_LowerMin_IR };
#endif      // sensors IR
#ifdef DO_SENSORS_DB
Ranges_t rangeDB    = { default_UpperMax_DB, default_UpperBand_DB,
                        default_LowerBand_DB, default_LowerMin_DB };

#endif      // do sensors_db

#endif      // do sensors

// ------------------------------------------------------------------------------------------------
// global #defines and variables used to retain value while loop goes in and out from arduino main
// ------------------------------------------------------------------------------------------------
#ifdef DO_SERIAL
bool serialSetup (void);
void newline_emit (void);

unsigned char       crlf[2]      = { '\n', '\r' };

#ifdef DO_SERIAL_DEBUG_DEBOUNCE
unsigned long       bitsNear;
unsigned long       bitsFar;
int                 near_bitsct;
int                 far_bitsct;
unsigned long       runningdebug_ct;
#endif      // do serial debug debounce

#ifdef DO_SERIAL_DEBUG
unsigned char showHex_1 (unsigned char thisone);
unsigned char showHex_2 (unsigned char thisone);
void show32bits (unsigned long a32bits);

unsigned char       hexchars[16] = { '0', '1', '2', '3',
                                     '4', '5', '6', '7',
                                     '8', '9', 'A', 'B',
                                     'C', 'D', 'E', 'F' };
unsigned long       runningloop_ct;
#endif      // do serial_debug
#else
#define newline_emit()
#endif      // do serial

// ================================================================================================
#ifdef DO_SENSORS
// ------------------------------------------------------------------------------------------------
// active variables for the IR and DB sensors are used to avoid complex ifdefing, not present? false.
// ------------------------------------------------------------------------------------------------

Time_t              millis_lastsample_IR;
Time_t              millis_lastsample_DB;

bool                prev_activeNearRT;
bool                prev_activeFarRT;
bool                reactToSensors_IR;
bool                reactToSensors_DB;

#endif  // do sensors

// ================================================================================================

// #define             DO_DEBUG_CHUNKS
#define             CHUNKS   (100)

// ------------------------------------------------------------------------------------------------
// the basic functionality is the periodic manipulation of pins, the basis for periodic is microseconds.
// the manipulation active right now is the one described by the values pointed to by pSeqCurr.
// volatile attibute is important because it is a global that can be changed by any running code.
// _ITP_ variables track the outer loop for timing the initiation of interactions with platform (microsecond scale)
// _ILP_ variables track when transitions in the level need to occur                            (microsecond scale)
// _SNS_ variables track how often to diving into sensors and get a value                       (millisecond scale)
// ------------------------------------------------------------------------------------------------
volatile pSequence_t  pSeqCurr;
volatile pSequence_t  pSeqNext;

volatile Time_t     micros_ILP_StartThisChunk;          // a point in time described uniquely by the value
volatile Time_t     micros_ILP_SoFarThisChunk;          // a computed value between now and Start
volatile Time_t     micros_ILP_ChunksDoneCt;            // used to track counting N equal divisions per LP

volatile Time_t     micros_ILP_SoFarThisLP;             // an accumulation of chunk-triggering triggers

#ifdef DO_SENSORS
volatile Time_t     micros_SNS_StartThisSampleLP;       // a point in time described uniquely by the value
volatile Time_t     micros_SNS_SoFarThisSampleLP;       // a computed value between now and Start

#define SENSORS_LP  do_my_min((Value_t)MICROS_PER_SAMPLE_DB,(Value_t)MICROS_PER_SAMPLE_IR)
#endif

// ================================================================================================
// ------------------------------------------------------------------------------------------------
// inherent definition of Moving Averages API, not within "ifdef"
// ------------------------------------------------------------------------------------------------
// use canonical base type for abstractions
// ------------------------------------------------------------------------------------------------
typedef unsigned32_t    MAWhich_t;

// ------------------------------------------------------------------------------------------------
// control the total number of values that can be retained to compute a specific moving average
// ------------------------------------------------------------------------------------------------
#define             MA_VALUES       (31)

// ------------------------------------------------------------------------------------------------
// one data structure supports one storing a series of numbers and computing a moving average.
// ------------------------------------------------------------------------------------------------
typedef struct MovingAverage_s
{
    Value_t             values[MA_VALUES];

    // #values when (first==last)-- ((i == 0) ? 0 : ((i == 1) ? 1 : MA_VALUES)) : i
    int                 values_i;                       // range = 0:MA_VALUES
    int                 values_iFirst;                  // range = 0:(MA_VALUES-1)
    int                 values_iLast;                   // range = 0:(MA_VALUES-1)

    Value_t             value_tempUtility;              // local use may always overwrite
    Value_t             value_Cycle;                    // local use as designed and implemented
}   MovingAverage_t, *pMovingAverage_t;

void Averages_AddNewValue (pMovingAverage_t pMA, MAWhich_t MA_Which, Value_t MA_Value);
#define             MA_WHICH_ALL    ((MAWhich_t) 0)

Value_t Averages_Calculated (pMovingAverage_t pMA, MAWhich_t MA_Which);

// sensors DB definition using Moving Averages API ================================================
#ifdef DO_SENSORS
// ------------------------------------------------------------------------------------------------
// need data variables for moving average recording and computational tasks
// ------------------------------------------------------------------------------------------------
MovingAverage_t     sensors_DB_MA;
#endif      // do sensors

// built-in tracking API definition using Moving Averages API ===================================
#ifdef DO_TRACK_API
// ------------------------------------------------------------------------------------------------
// need data variables for moving average recording and computational tasks
// ------------------------------------------------------------------------------------------------
MovingAverage_t     track_MA;
#endif  // do track api

// ------------------------------------------------------------------------------------------------
// forward declarations of C functions within this file that the user code is allowed to reference.
// ------------------------------------------------------------------------------------------------
Value_t         do_my_min (Value_t value_a, Value_t value_b);
Time_t          calcMicrosSince (Time_t TimeInPast);
Time_t          calcMillisSince (Time_t TimeInPast);

// ------------------------------------------------------------------------------------------------
// pull in the code from user,
// ------------------------------------------------------------------------------------------------
#include "sequence_my.h"

// ------------------------------------------------------------------------------------------------
// forward declarations of C functions within this file in order to use old-school file organization.
// ------------------------------------------------------------------------------------------------
void            setup (void);
void            startover (pSequence_t pSeq);

void            seq_SendBurst (pSequence_t pSeq);

bool            debounceFromSamples (Value_t *pValue, bool sensorActive, pRanges_t pRange);

void            ResetStartThisChunk (void);
void            ResetChunksDoneCt (void);
void            ResetChunks (void);
void            ResetSample (void);

#ifdef DO_TRACK_API
void            ma_DumpValues (MAWhich_t MA_Which);
void            ma_NewValue (MAWhich_t MA_Which, Value_t MA_Value);
#endif      // do track API

#ifdef DO_SERIAL_DEBUG_DEBOUNCE
bool            debug_ShowBits (bool param_ActiveNear, bool param_sampledNear, bool param_ActiveFar, bool param_sampledFar);
#endif      // do serial debug debounce

// ================================================================================================
// based on build parameters, compile one set of the fundamental and required "setup" and "loop" Arduino functions
// ================================================================================================

// ###########################################################
// #define TEST_SOUND_DB
#ifdef TEST_SOUND_DB
int sensor_value;
unsigned long abs_value;
int threshold = 0x40;

void setup (void)
{
    if (serialSetup ())
    {
        Serial.write (':');
    }

    pinMode (SENSOR_PIN_FAR, INPUT);
}


void loop ()
{
    delay (500);
    sensor_value = analogRead(SENSOR_PIN_FAR);
    show32bits (sensor_value & 0xffFFF);
    abs_value = (unsigned long) abs(sensor_value - threshold);
    show32bits (abs_value & 0xFffFF);
    newline_emit ();
}
// ###########################################################
#else

// ================================================================================================
// The normal build option will include the sources within this #ifdef
// ================================================================================================

// ------------------------------------------------------------------------------------------------
// "loop" is called continuously as the idle task under Arduino "RTOS", nothing you can do about it.
// SENSORS_LP tries to had the fact that choices about period length require comparing for minimum.
// ------------------------------------------------------------------------------------------------
void loop (void)
{
    int             i;
    Value_t         CurrentAverage;

    Time_t          micros_Math;
    Time_t          micros_ILP_RightNow;

    Channels_t  thisLPsChans;
    bool            sendSeq;

#ifdef DO_SENSORS
    bool            activeNearRT;
    bool            activeFarRT;

    Time_t          millis_Math;

    bool            sampledNear;
    bool            sampledFar;
#endif

#ifdef DO_SERIAL_DEBUG
    bool            emit_newline;
#endif      // do serial debug

#ifdef DO_SENSORS
    activeNearRT = activeFarRT = false;
    sampledNear = sampledFar = false;
#endif

#ifdef DO_SERIAL_DEBUG
    emit_newline = false;
#endif      // do serial debug

    // --------------------------------------------------------------------------------------------------
    // block entry into sequence and/or sensor update until enough time has passed to make it worthwhile.
    // Sensors and LED updates are done on boundaries calculated by comparing now to then.
    // ----------------------------------------------------------------------------------------

// ************************************************************************************************
// ----------------------------------------------------------------------------------------
#ifdef DO_SENSORS
    // ----------------------------------------------------------------------------------------
    // important to remember that sensor timing between checks is independent of sequence timing.
    // ----------------------------------------------------------------------------------------

    // ----------------------------------------------------------------------------------------
    // Sensors LP is aligned with outer time loop but check for need to check sensors gates entry.
    // ----------------------------------------------------------------------------------------
    micros_SNS_SoFarThisSampleLP = calcMicrosSince (micros_SNS_StartThisSampleLP);
#ifdef DO_TRACK_API_SENSOR
    ma_NewValue (micros_SNS_SoFarThisSampleLP, TRACK_MICROS);
    ma_DumpValues (TRACK_MICROS);
#endif  // DO_TRACK macros
    if (micros_SNS_SoFarThisSampleLP >= SENSORS_LP)                 // has LP expired?
    {
        ResetSample ();

        // ----------------------------------------------------------------------------------------
        // we got through the micros gate from inner loop, now,
        // does a sensor need a sample at millisecond scale?
        // ----------------------------------------------------------------------------------------

#ifdef DO_TRACK_LP_SENSOR
        ma_NewValue (micros_SNS_SoFarThisSampleLP, TRACK_LP);
        ma_DumpValues (TRACK_LP);
#endif  // DO_TRACK LP

        sampledNear = false;
        sampledFar = false;

// ************************************************************************************************
#ifdef DO_SENSORS_IR
        // ----------------------------------------------------------------------------------------
        if (reactToSensors_IR)
        {
            millis_Math = calcMillisSince (millis_lastsample_IR);
            if (millis_Math > MILLIS_PER_SAMPLE_IR)
            {
#ifdef DO_TRACK_IR_MILLIS
                ma_NewValue (millis_Math, TRACK_IR_MILLIS);
                ma_DumpValues (TRACK_IR_MILLIS);
#endif  // DO_TRACK IR millis
                millis_lastsample_IR = CHIPCT_MILLIS;
#ifdef ACTIVE_SENSORS_IR_NEAR
                sampledNear = true;
                activeNearRT = debounceFromSamples (&lastNearValue,
                                                    (digitalRead(SENSOR_PIN_NEAR) == ACTIVE),
                                                    &rangeIR);

#endif      // near
#ifdef ACTIVE_SENSORS_IR_FAR
                sampledFar = true;
                activeFarRT = debounceFromSamples (&lastFarValue,
                                                   (digitalRead(SENSOR_PIN_FAR) == ACTIVE),
                                                   &rangeIR);
#endif      // far
            }   // debounce millis expired
        }   // react to IR
#endif  // do sensors IR

// ************************************************************************************************
#ifdef DO_SENSORS_DB
        // ----------------------------------------------------------------------------------------
        if (reactToSensors_DB)
        {
            millis_Math = calcMillisSince (millis_lastsample_DB);
            if (millis_Math > MILLIS_PER_SAMPLE_DB)
            {
#ifdef DO_TRACK_DB_MILLIS
                ma_NewValue (millis_Math, TRACK_DB_MILLIS);
                ma_DumpValues (TRACK_DB_MILLIS);
#endif  // DO_TRACK DB millis
                millis_lastsample_DB = CHIPCT_MILLIS;
#ifdef ACTIVE_SENSORS_DB_NEAR
                sampledNear = true;
                i = analogRead(SENSOR_PIN_NEAR);                // read analog value of digital or analog sensor input
                i &= ~0xFF;

                // calculate the average of the previous N values (n=0?0, n=1?value, n>1?average), ignore current value
                // Update the range limiting movement based on history
                CurrentAverage = Averages_Calculated (&sensors_DB_MA, MA_WHICH_ALL);
                CurrentAverage &= ~0xFF;
                UpdaterangeDB (CurrentAverage);

#define DO_DEBUG_AVG_VS_LATEST
#ifdef DO_DEBUG_AVE_VS_LATEST
    Serial.write ('[');
    show32bits (i);
    Serial.write (':');
    show32bits (CurrentAverage);
    Serial.write (']');
    emit_newline = true;
#endif      // do debug avg vs latest

                // now compare the current reading from the moving average +/- 1, reading goes down when sound goes up
                activeNearRT = debounceFromSamples (&lastNearValue,
                                                    i,
                                                    &rangeDB);

                Averages_AddNewValue (&sensors_DB_MA, MA_WHICH_ALL, i);

#ifdef DO_DEBUG_MA
                emit_newline = true;
#endif      // do debug MA
#endif      // active near

#ifdef ACTIVE_SENSORS_DB_FAR
// bugbugbug                sampledFar = true;
// bugbugbug                i = analogRead(SENSOR_PIN_FAR);
// bugbugbug same as above for near
// bugbugbug                activeFarRT = debounceFromSamples (&lastFarValue,
// bugbugbug                                                 (i > DB_BOUNDARY),
// bugbugbug                                                 &rangeDB);
#endif
            }   // expired
        }   // if react to DB
#endif      // sensors DB

        // ----------------------------------------------------------------------------------------
#ifdef DO_SERIAL_DEBUG_DEBOUNCE
        emit_newline = debug_ShowBits (activeNearRT, sampledNear, activeFarRT, sampledFar);
#endif      // debounce debug

        // "sampledNear" means the sensor check timer went off and also maybe the sensor was checked
        if (sampledNear)
        {
            if ( (pSeqCurr->millisPerThisCycle > 0) ||
                 (activeNearRT != prev_activeNearRT) )
            {
                // this loop on the MyBlinky side only manages the current sequence
                // but it does have to let the user switch sequences based on private reasoning.
                // putting the choice of cycling based on time into user space is done by
                //   calling into the user's sensor analysis even if no changes occur.
                //   this also means a user waiting for 1000 milliseconds before switching
                //   will be called each sensor period until 1000 milliseconds are accumulated.
                //   thus the minimum wait time for the user is one sensor sample period.
                //
                // note this value is set on sensor time, transition to next sequence
                // needs to occur on display time.  pSeqCurr referenced until then.
                if (pSeqNext == NULL)
                {
                    // Analyze can return NULL or can return the sequence to change to.
                    pSeqNext = mySeq_MrB_MyNearSensorAnalyze (pSeqCurr, activeNearRT, prev_activeNearRT);
                }


                // user decides what to return: a sequence to begin executing when this LP completes
                // but first let's finish the current beat as currently configured
#ifdef DO_DEBUG_CYCLING
                if (activeNearRT != prev_activeNearRT)
                {
                    Serial.write ('b');
                    emit_newline = true;
                }
#endif      // do debug cycle sequences
            }

            // update previous without concern to value of current
            prev_activeNearRT = activeNearRT;
            prev_activeFarRT = activeFarRT;
        }   // sampled near
    }   // did sensor LP expire?

#endif      // do sensors

    // ----------------------------------------------------------------------------------------
    // Sequence and sensors run on different TPs.
    //
    // has it been long enough since we last dove into the main body of the loop for sequence?
    // 12 microseconds per loop seems to be consumed outside the "loop" doing Arduino RTOS stuff.
    // ----------------------------------------------------------------------------------------
    // the current sequence is active from Start to Stop, calculated when sequence established as current.
    // ----------------------------------------------------------------------------------------
    // switching LP is aligned with outer time loop but check for need to make changes gates entry.
    // ----------------------------------------------------------------------------------------
    // ----------------------------------------------------------------------------------------
    // for driving sequences out through the LEDs, count micros up every loop just like sensors
    // 12usec recorded as time spent in Arduino can be sloppy and we can still track 60BPM's 50usec chunks
    // ----------------------------------------------------------------------------------------
    micros_ILP_SoFarThisChunk = calcMicrosSince (micros_ILP_StartThisChunk);
    if (micros_ILP_SoFarThisChunk > pSeqCurr->MicrosPerChunkOfLP)
    {
        ResetStartThisChunk ();

        micros_ILP_SoFarThisLP += micros_ILP_SoFarThisChunk;

        sendSeq = false;        // most common case is not to NOT send a sequence, only when changes

        // if the last time through was for the last chunk, the increment of the count will be caught here
        if (micros_ILP_ChunksDoneCt >= CHUNKS)              // done them all, not the same as first call ever
        {
#ifdef DO_DEBUG_CHUNKS
    newline_emit ();
    Serial.write ('-');
    show32bits (pSeqCurr->LP);
    Serial.write ('-');
    show32bits (pSeqCurr->MicrosPerChunkOfLP);
    Serial.write ('-');
    show32bits (micros_ILP_SoFarThisLP);
    Serial.write ('-');
#endif      // do debug chunks
            // all CHUNKS of LP occured, restart gateway
            ResetChunksDoneCt ();             // continue on, no chunks have been processed this bits
            micros_ILP_SoFarThisLP = 0;

            // all CHUNKS of LP occured, move to the next byte to drive out
            pSeqCurr->pCurrChans++;
            pSeqCurr->i++;
            if (pSeqCurr->i >= pSeqCurr->ct)
            {
                pSeqCurr->i = 0;
                pSeqCurr->pCurrChans = pSeqCurr->pChans;
            }
        }

        // handle the pre-active inactive region as special case so every chunk doesn't have to consider
        if (micros_ILP_ChunksDoneCt == 0)
        {
            sendSeq = true;

            // if pre-active region size > 0, must start inactive
            if (pSeqCurr->ActiveFirstChunk > 0)
                thisLPsChans   = 0;                             // there is an inactive region, starting off with power off
            else
                thisLPsChans   = *pSeqCurr->pCurrChans;         // the entire LP is active, whether on or off
        }
        else
        {
            // not past limit (forced to zero), and not naturally zero,
            // if active past 0, is pre-active inactive period, leave it
            // if don't need to change from inactive to active, leave bits alone
            if (micros_ILP_ChunksDoneCt == pSeqCurr->ActiveFirstChunk)
            {
                sendSeq = true;
                thisLPsChans = *pSeqCurr->pCurrChans;
            }   // found start after first percent

            // if the special case exists where there is post-active inactive period (% less than 100%),
            //    if we're on that chunk, need to assert inactive
            if (pSeqCurr->ActiveLastChunk < (CHUNKS-1))
            {
                if (micros_ILP_ChunksDoneCt == (pSeqCurr->ActiveLastChunk+1))
                {
                    sendSeq = true;
                    thisLPsChans = 0;
                }
            }
        }   // in the chunks, not at the start

        micros_ILP_ChunksDoneCt++;                          // first call count goes from 0 to 1

        if (sendSeq)
        {
            if (pSeqCurr->ActiveInverted)
                thisLPsChans = ~thisLPsChans;                 // invert the bits indicated as "active"
            seq_DriveAllChans (thisLPsChans, pSeqCurr->last);
            pSeqCurr->last = thisLPsChans;
        }  // triggered to send something

        // ----------------------------------------------------------------------------------------
        // a general purpose trick for features to cause execution of some code after reading sensors before display.
        // only allow this transition to occur on the BPM for the current (not next) sequence
        // ----------------------------------------------------------------------------------------
        if (pSeqNext)       // somebody asked us to do what we do, start anew with returned sequence
        {
#ifdef DO_DEBUG_CYCLING
            Serial.write ('B');
            emit_newline = true;
#endif      // do debug cycle sequences

            // when an isBurst sequence is returned, blast it out, then continue with current
            if (pSeqNext->isBurst)
            {
                seq_SendBurst (pSeqNext);
                pSeqNext = NULL;
            }   // continue with pSeqCurrent

            // do we still need to cycle?
            if (pSeqNext)
            {
                // switch focus to the new cycle to run the next time into this loop function
                pSeqCurr = pSeqNext;

                // now that we have consumed the request for a cycle, allow the analyze to run again.
                pSeqNext = NULL;

                if (pSeqCurr->restore)
                {
                    mySeq_MrB_RestoreSeq (pSeqCurr);
                }
                else
                {
                    mySeq_MrB_ResetSeq (pSeqCurr);
                }   // restore or reset?
            }
        }   // somebody left an indication in pSeqNext to take some action
    }   // one chunk of the current level period (1/2 of a beat) has occured

#ifdef DO_SERIAL_DEBUG
    if (emit_newline)
    {
        newline_emit ();
    }
#endif
} // loop

// ------------------------------------------------------------------------------------------------
// the remainder of this source is about interacting with the Arduino "OS" and the Atmel "platform"
// ------------------------------------------------------------------------------------------------

// ------------------------------------------------------------------------------------------------
// if user interrupts setup by pressing enter, drop into file download mode
// if no user interrupt and flash not valid, drop into file download mode
// if no user interrupt and flash valid, start running
// ------------------------------------------------------------------------------------------------
void setup(void)
{
    int i;

    Random_Init ();

#ifdef DO_SERIAL
    if (serialSetup ())
    {
        Serial.write (':');
    }

#ifdef DO_PERSISTENT
    if (serialUserBreak (4))
    {
        getNewSequence (pSeqCurr);
    }

    readFlash ();

    if (!isContentValid (pSeqCurr))
    {
#ifdef DO_SERIAL_DEBUG
        Serial.write ('I');
#endif  // serial debug
    }
#ifdef DO_SERIAL_DEBUG
    else
    {
        Serial.write ('P');
    }
#endif  // serial debug

#else   // not do persistent

#ifdef DO_SERIAL_DEBUG
    Serial.write ('?');
#endif  //  // serial debug

#endif  // not do persistent

#ifdef DO_SERIAL_DEBUG
    newline_emit ();
#endif  // do serial debug
#endif  // do serial

    // sequence data setup only, returning the sequence descriptor to start with, no new requested
    pSeqNext = NULL;
    pSeqCurr = mySeq_MrB_SetMyData ();      // can return NULL but shouldn't during init
    myCycle_BeginSequence (pSeqCurr);

    // set the digital channel pin as output:
    for (i=0; i < 8; i++)
    {
        pinMode(pins[i], OUTPUT);
    }

#ifdef DO_SENSORS_IR
    reactToSensors_IR = true;
#ifdef ACTIVE_SENSORS_IR_NEAR
    pinMode (SENSOR_PIN_NEAR, INPUT);
#endif
#ifdef ACTIVE_SENSORS_IR_FAR
    pinMode (SENSOR_PIN_FAR, INPUT);
#endif
#else
    reactToSensors_IR = false;
#endif  // not doing IR sensor

#ifdef DO_SENSORS_DB
    reactToSensors_DB = true;
    analogReadResolution (16);          // Arduino says do this so when use 16-bit, no code delta.
#ifdef ACTIVE_SENSORS_DB_NEAR
    pinMode (SENSOR_PIN_NEAR, INPUT);
#endif
#ifdef ACTIVE_SENSORS_DB_FAR
    pinMode (SENSOR_PIN_FAR, INPUT);
#endif
#else
    reactToSensors_DB = false;
#endif  // not doing DB sensor

    // encapsulation of all the settings to a starting position, including sensor tracking if enabled
    startover (pSeqCurr);

    Serial.write ('>');                 // setup has completed, see what the time is in monitor
    newline_emit ();
} // setup

// ------------------------------------------------------------------------------------------------
void  seq_ForceAllChansOff (void)
{
    int   i;

    for (i=0; i < 8; i++)
    {
        digitalWrite (pins[i], OFF);
    }
}   // seq_ForceAllChansOff

// ------------------------------------------------------------------------------------------------
Time_t do_my_min (Time_t a, Time_t b)
{
    if (a > b)
        return (b);
    else
        return (a);
}   // do_my_min

// ------------------------------------------------------------------------------------------------
// when next percent period check occur,
//  in initial case: code will think to start new chunk, and move to the first chunk for directions
//  in normal case: chunk count will reach maximum, count changed to zero, move to next LP period
// ------------------------------------------------------------------------------------------------
void ResetChunksDoneCt (void)
{
    micros_ILP_ChunksDoneCt = 0;
}

// ------------------------------------------------------------------------------------------------
void ResetStartThisChunk (void)
{
    micros_ILP_StartThisChunk = CHIPCT_MICROS;
}

// ------------------------------------------------------------------------------------------------
void ResetChunks (void)
{
    ResetStartThisChunk ();
    ResetChunksDoneCt ();
}


// ------------------------------------------------------------------------------------------------
void ResetSample (void)
{
    micros_SNS_StartThisSampleLP = CHIPCT_MICROS;
}

// ------------------------------------------------------------------------------------------------
void startover (pSequence_t pSeq)
{
    ResetChunks ();

    ResetSample ();

#ifdef DO_SERIAL_DEBUG_DEBOUNCE
    bitsNear = 0;
    bitsFar = 0;
    near_bitsct = 0;
    far_bitsct = 0;
    runningdebug_ct = 0;
#endif

#ifdef DO_TRACK_API
    // clean up the data structures used to calculate average values over time
    Averages_Init (&sensors_DB_MA);
    Averages_Init (&track_MA);
#endif

#ifdef DO_SERIAL_DEBUG
    runningloop_ct = 0;
#endif  // serial debug

#ifdef DO_SENSORS
    prev_activeNearRT = false;
    prev_activeFarRT = false;

    lastNearValue = 0;
    lastFarValue = 0;

#ifdef DO_SENSORS_IR
    millis_lastsample_IR = CHIPCT_MILLIS;                // current # millis
#endif  // IR

#ifdef DO_SENSORS_DB
    millis_lastsample_DB = CHIPCT_MILLIS;                // current # millis
#endif  // DB

    mySetSensorData ();                             // user decides initial state for sensors, set current to true, true
#endif  // sensors

    // Analyze can return NULL or can return the sequence to change to.  Flag this is a special case call
    pSeqNext = NULL;
    pSeqCurr = mySeq_MrB_MyNearSensorAnalyze (NULL, false, false);
    myCycle_BeginSequence (pSeqCurr);
} // startover

#ifdef DO_SENSORS
// ------------------------------------------------------------------------------------------------
bool    debounceFromSamples (Value_t *pValue, bool sensorActive, pRanges_t pRange)
{
    if (sensorActive)
    {
        if ((*pValue) < pRange->upper_max)
            (*pValue)++;                                 // C precedence requires parens around "*p"

        if ((*pValue) >= pRange->upper_bnd)
            return (true);
        else
            return (false);
    }
    else
    {
        if ((*pValue) > pRange->lower_min)
            (*pValue)--;

        if ((*pValue) <= pRange->lower_bnd)
            return (false);
        else
            return (true);
    }
}   // debounceFromSamples
#endif

// ------------------------------------------------------------------------------------------------
//
void seq_calcTransitionActiveMicros (pSequence_t pSeq)
{
    Value_t temp;

    // precision lost when divide microseconds (huge number) by N chunks (the answer is still in microseconds)
    //     to get "rounded up microseconds that occur during 1 chunk of the LP"
    //     multiplying by the "% of LP that sequence wants the period to consume"
    // results in "number of microseconds that occur during 1 chunk of the LP"
    // the central timing loop using this information starts LP over at zero microseconds each time LP expires

    temp = pSeq->LP / CHUNKS;                                   // get truncated, not rounded version

    temp = temp / 2;                                            // truncate the result down to half or half-1

    if ((pSeq->LP % CHUNKS) != 0)
        temp = pSeq->LP + temp;
    else
        temp = pSeq->LP;

    pSeq->MicrosPerChunkOfLP = temp / CHUNKS;                   // if more than 1/2 added, integer math truncates up

    // a percentage of !0 generates the start/stop matches for the entire LP for this sequence
    // a percentage of 0 indicates using a random number sequence to set the start and end of an ON or OFF percent
    if (pSeq->ActiveChunkPct == 0)
    {
        temp = Random_Next ();
    }
    else
    {
        temp = pSeq->ActiveChunkPct;
    }

    // temp contains an integer value indicating the percentage AS A PERCENTAGE (0-100)
    if (temp >= 100)
    {
        pSeq->ActiveFirstChunk = 0;
        pSeq->ActiveLastChunk = CHUNKS-1;
    }
    else
    {
        pSeq->ActiveFirstChunk = ((100 - temp)/2);      // 0-based count, so 50% of 100 results in 25 as first
        pSeq->ActiveLastChunk = pSeq->ActiveFirstChunk + temp;           //            and 75 as last
    }

#ifdef DO_DEBUG_CHUNKS
    newline_emit ();
    Serial.write ('#');
    show32bits (pSeq->MicrosPerChunkOfLP);
    Serial.write ('$');
    show32bits ((unsigned long)  pSeq->ActiveFirstChunk);
    Serial.write ('|');
    show32bits ((unsigned long) pSeq->ActiveLastChunk);
    Serial.write ('>');
#endif      // do debug chunks
}   // seq_calcTransitionActiveMicros

// ------------------------------------------------------------------------------------------------
void    seq_DriveAllChans (Channels_t param_chansThis, Channels_t param_chansLast)
{
    Channels_t   chkChan;
    int         i;

    chkChan = chan1;

    noInterrupts ();
    for (i=0; i < 8; i++)
    {
        if (  (param_chansThis & chkChan) !=
              (param_chansLast & chkChan)  )
        {
            pinMode(pins[i], OUTPUT);
            if (param_chansThis & chkChan)
            {
                digitalWrite (pins[i], ON);
            }
            else
            {
                digitalWrite (pins[i], OFF);
            }
        }   // did this chan change

        chkChan = chkChan << 1;
    }   // for each chan
    interrupts ();
}   // seq_DriveAllChans

// ----------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------
void seq_SendBurst (pSequence_t pSeq)
{
    pSeq->pCurrChans = pSeq->pChans;

    seq_ForceAllChansOff ();                        // turn all off
    pSeq->last = 0;

    for (pSeq->i=0; pSeq->i < pSeq->ct; pSeq->i++)
    {
        seq_DriveAllChans (*pSeq->pCurrChans, pSeq->last);
        pSeq->last = *pSeq->pCurrChans;
        pSeq->pCurrChans++;
    }   // for

    seq_ForceAllChansOff ();                        // turn all off
    pSeq->last = 0;
}   // seq_SendBurst

// ------------------------------------------------------------------------------------------------
#ifdef DO_SERIAL_DEBUG_DEBOUNCE
bool  debug_ShowBits (bool param_ActiveNear, bool param_sampledNear, bool param_ActiveFar, bool param_sampledFar)
{
#ifdef DUMP_BITS
    bool            dumpbits;
#endif
    bool            my_emit_newline;

    my_emit_newline = false;

#ifdef DUMP_BITS
    dumpbits = false;
    if (param_sampledNear)
    {
        bitsNear = bitsNear << 1;
        bitsNear = bitsNear & 0xFFFFFFFE;
        if (param_ActiveNear) bitsNear = bitsNear | 1;

        if (++near_bitsct >= 32)
        {
            near_bitsct = 0;
            dumpbits = true;
        }
    }   // one sample changed state

    if (param_sampledFar)
    {
        bitsFar <<= 1;
        bitsFar &= 0xFFFFFFFE;
        if (param_ActiveFar)  bitsFar = bitsFar | 1;

        if (++far_bitsct >= 32)
        {
            far_bitsct = 0;
            dumpbits = true;
        }
    }   // one sample changed state

    if (dumpbits)
    {
        runningdebug_ct++;
        if (runningdebug_ct < 400)
        {
            Serial.write ((param_sampledNear) ? '!' : '-');
            show32bits (bitsNear);
            Serial.write ((param_sampledFar) ? '!' : '-');
            show32bits (bitsFar);
            newline_emit ();
        }
    }
#endif  // dump bits

    if (param_sampledNear || param_sampledFar)
    {
        if ((param_ActiveNear != prev_activeNearRT) ||
            (param_ActiveFar != prev_activeFarRT))
        {
#ifdef DUMP_SAMPLE_CTS
            Serial.write ('(');
            showHex_2 ((unsigned char) lastNearValue);
            Serial.write (':');
            showHex_2 ((unsigned char) lastFarValue);
            Serial.write (')');
            my_emit_newline = true;
#endif  // dump sample cts

#ifdef DUMP_STATE
            if (param_ActiveNear != prev_activeNearRT)
            {
                Serial.write ((prev_activeNearRT) ? 'N' : 'n');
                Serial.write ((param_ActiveNear) ? 'N' : 'n');
            }
            if (param_ActiveFar != prev_activeFarRT)
            {
                Serial.write ((prev_activeFarRT) ? 'F' : 'f');
                Serial.write ((param_ActiveFar) ? 'F' : 'f');
            }
            my_emit_newline = true;
#endif  // dump state
        }   // changed near or far
    }   // sampled near or sampled far

    return (my_emit_newline);

}   // debug_ShowBits
#endif

#endif  // not building sound sensor test

#ifdef DO_SERIAL
// ------------------------------------------------------------------------------------------------
bool serialSetup (void)
{
    int try_ct = 0;

    Serial.begin(9600); // Begin your serial monitor first before setting up scc

    while (!Serial)
    {
        delay (500);
        ; // wait for serial port to connect. Needed for native USB port only
        if (++try_ct > 4)
        {
            return (false);
        }
    }   // while

    return (true);
}   // serialSetup

#ifdef DO_SERIAL_DEBUG
// ------------------------------------------------------------------------------------------------
unsigned char showHex_1 (unsigned char thisone)
{
    Serial.write (&hexchars[  thisone      & 0xF], 1);
}   // showHex_1

// ------------------------------------------------------------------------------------------------
unsigned char showHex_2 (unsigned char thisone)
{
    showHex_1 ((thisone >> 4) & 0xF);
    showHex_1 ( thisone       & 0xF);;
}   // showHex_2

// ------------------------------------------------------------------------------------------------
void show32bits (unsigned long a32bits)
{
    showHex_2 ((a32bits >> 24) & 0xFF);
    showHex_2 ((a32bits >> 16) & 0xFF);
    showHex_2 ((a32bits >>  8) & 0xFF);
    showHex_2 ((a32bits >>  0) & 0xFF);
}   // show32bits
#endif  // do serial debug

// ------------------------------------------------------------------------------------------------
void newline_emit (void)
{
   Serial.write (&crlf[0], 2);
}
#endif  // do serial

#ifdef DO_TRACK_API
// ------------------------------------------------------------------------------------------------
// clean up the data structures used to calculate average values over time
// ------------------------------------------------------------------------------------------------
void Averages_Init (pMovingAverage_t pMA)
{
    pMA->value_Cycle = 0;
    pMA->value_tempUtility = 0;
    pMA->values_i = 0;
    pMA->values_iFirst = 0;
    pMA->values_iLast = 0;
    memset ((void *) &pMA->values, 0, MA_VALUES*(sizeof(Value_t)));
}   // Averages_Init

// ------------------------------------------------------------------------------------------------
void Averages_AddNewValue (pMovingAverage_t pMA, MAWhich_t MA_Which, Value_t MA_Value)
{
    int spot;

#ifdef DO_DEBUG_MA
        Serial.write ('M');
        show32bits (MA_Value);
#endif
    if (pMA->values_i == 0)
    {
        pMA->values_i = 1;           // leave first == last, i == 1, one value
    }   // nothing there now
    else
    {   // something there now
        if (pMA->values_i < MA_VALUES)
        {
            pMA->values_i++;
            pMA->values_iLast++;
            if (pMA->values_iLast >= MA_VALUES)
                pMA->values_iLast = 0;
        }
        else
        {   // (pMA->values_i == MA_VALUES), add value at last and move first, but don't change i
            pMA->values_iLast++;
            if (pMA->values_iLast >= MA_VALUES)
                pMA->values_iLast = 0;
            pMA->values_iFirst++;
            if (pMA->values_iFirst >= MA_VALUES)
                pMA->values_iFirst = 0;
        }   // exactly full, move first and last (which are not equal to each other)
    }   // something there now

    pMA->values[pMA->values_iLast] = (MA_Value | MA_Which);

#ifdef DO_DEBUG_MA
    Serial.write (':');
    show32bits ((pMA->values_iFirst << 16) | ( pMA->values_iLast << 8) |  (pMA->values_i));
    Serial.write ('!');
#endif
}   // Averages_AddNewValue

// ------------------------------------------------------------------------------------------------
Value_t Averages_Calculated (pMovingAverage_t pMA, MAWhich_t MA_Which)
{
    int i;
    int checked;
    int matched;
    Value_t mathvar;

    mathvar = 0;                // value returned if there are no values or no matches to type
    checked = 0;                // number of values of any type checked for match
    matched = 0;                // number of values matching type

    if (pMA->values_i > 0)
    {
        i = pMA->values_iFirst;

        while (true)
        {
            if (MA_Which == MA_WHICH_ALL)
            {
                mathvar += pMA->values[i];
                matched++;
            }
            else
            {
                if (pMA->values[i] & MA_Which)
                {
                    mathvar += (pMA->values[i] & TRACK_CLEARBITS);      // remove ID bits before doing math
                    matched++;
                }
            }

            checked++;
            if (checked >= pMA->values_i)
                break;

            i++;
            if (i >= MA_VALUES)
            {
                i = 0;
            }

        }   // while

        if (matched > 0)
        {
            mathvar = mathvar / matched;
        }
    }   // if any values

#ifdef DO_DEBUG_MA
    Serial.write ('[');
    show32bits (mathvar);
    Serial.write (':');
    show32bits (matched);
    Serial.write (']');
#endif      // do debug ma

    return (mathvar);
}   // Averages_Calculated
#endif      // do track api

#ifdef DO_SENSORS_DB
// ------------------------------------------------------------------------------------------------
// Update the Range for DB to be "any move by one from the current moving average is a trigger"
// ------------------------------------------------------------------------------------------------
void UpdaterangeDB (Value_t Value)
{
    rangeDB.upper_max = Value+2;
    rangeDB.upper_bnd = Value+1;
    rangeDB.lower_bnd = Value-1;
    rangeDB.lower_min = Value-2;
}   // UpdaterangeDB
#endif      // do sensors db

#ifdef DO_TRACK_MA
// ------------------------------------------------------------------------------------------------
void ma_DumpValues (MAWhich_t MA_Which)
{
    track_MA.value_Cycle++;

    if (track_MA.value_Cycle > 5)
    {
        Serial.write ('!');
        show32bits (Averages_Calculated (&track_MA, MA_Which));
        Serial.write (':');
        show32bits (track_MA.values_i);
        Serial.write ('!');
        newline_emit ();
        track_MA.value_Cycle = 0;
    }
}   // ma_DumpValues

// ------------------------------------------------------------------------------------------------
void ma_NewValue (MAWhich_t MA_Which, Value_t MA_Value)
{
    Averages_AddNewValue (&track_MA, MA_Which, MA_Value);
}   // ma_NewValue
#endif      // do track api

// ------------------------------------------------------------------------------------------------
Time_t  calcMath32 (Time_t TimeNow, Time_t TimeInPast)
{
    Time_t          Math;

    if (TimeNow < TimeInPast)                           // did we roll past zero?
    {   // positive value, time past 0 plus time up to 0 from time in past
        Math = TimeNow + (0xFFFFFFFF - TimeInPast) + 1;
    }
    else
    {   // positive value, time from now to last
        Math = TimeNow - TimeInPast;
    }

    return (Math);
}   // calcMath32

// ------------------------------------------------------------------------------------------------
Time_t     calcMicrosSince (Time_t TimeInPast)
{
    return (calcMath32 (CHIPCT_MICROS, TimeInPast));
}   // calcMicrosSince

// ------------------------------------------------------------------------------------------------
Time_t     calcMillisSince (Time_t TimeInPast)
{
    return (calcMath32 (CHIPCT_MILLIS, TimeInPast));
}   // calcMillisSince

