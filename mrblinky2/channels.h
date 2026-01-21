/* ************************************************************************************************
 * channels.h       definition of hardware configuration of channels for any platform
 *
 * 2020/10/28       working prototype
 * 2020/11/16       cleaned up sequence transition
 * 2021/12/21       rewrite to drive assembled christmas tree lights
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 *
 ************************************************************************************************** */


#ifndef CHANNELS_H
#define CHANNELS_H

typedef unsigned char   Chans_t;
typedef unsigned char   Channels_t;

typedef Channels_t *pChannels_t;

#define             thisChan(x)      (1 << x)

#define             chan1           ((Channels_t) thisChan(0))
#define             chan2           ((Channels_t) thisChan(1))
#define             chan3           ((Channels_t) thisChan(2))
#define             chan4           ((Channels_t) thisChan(3))
#define             chan5           ((Channels_t) thisChan(4))
#define             chan6           ((Channels_t) thisChan(5))
#define             chan7           ((Channels_t) thisChan(6))
#define             chan8           ((Channels_t) thisChan(7))

#define             chan_none       ((Channels_t) 0)
#define             chanx           chan_none
#define             chan_all        (chan1 | chan2 | chan3 | chan4 | chan5 | chan6 | chan7 | chan8)

// ------------------------------------------------------------------------------------------------
// on the digital switch board, chan 1 is farthest from the power plug
// on the AC connections, what we call chan 1 closest to the power plug
// the wiring between the switch board and the pins on the Arduino is whack.
// this maps the pins on the Arduino to the external AC order
// ------------------------------------------------------------------------------------------------
#ifdef  PLATFORM_MR_BLINKY2
Channels_t       pins[8] = { 31, 35, 33, 29, 41, 43, 45, 39 };
#else
Channels_t       pins[8] = { 99, 99, 99, 99, 99, 99, 99, 99 };
#endif
#endif
