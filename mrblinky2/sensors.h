/* ************************************************************************************************
 * sensors.h        definition of hardware configuration of sensors for any platform
 *
 * 2020/10/28       working prototype
 * 2020/11/16       cleaned up sequence transition
 * 2021/12/21       rewrite to drive assembled christmas tree lights
 * 2022/01/06       completed cycles of sequences and percentage active, moving average tracking for sounds
 *
 ************************************************************************************************** */

#ifndef SENSORS_H
#define SENSORS_H

typedef int SENSOR_PIN_t;

// ------------------------------------------------------------------------------------------------
// on the digital switch board, chan 1 is farthest from the power plug
// on the AC connections, what we call chan 1 closest to the power plug
// the wiring between the switch board and the pins on the Arduino is whack.
// this maps the pins on the Arduino to the external AC order
// ------------------------------------------------------------------------------------------------
// on the DUE, analog pins A0 through A6 are predefined by arduino headers
// ------------------------------------------------------------------------------------------------
#ifdef  PLATFORM_MR_BLINKY2

#define             SENSOR_PIN_DB       ((SENSOR_PIN_t) (A2))
#define             SENSOR_PIN_IR       ((SENSOR_PIN_t) (50))

// ------------------------------------------------------------------------------------------------
// warning, these definitions are not appropriate for an input configured to INPUT_PULLUP.
// Arduino documentation and sensor document say that a HIGH signal sent/recvd on active.
// poorly written Arduino documentation mentions in passing that pullup inverts pin value,
// so when gizmo saids it drives HIGH into pin, we see it as LOW.  This software expects
// that but had to modified until cause for Active==LOW found.  Abstract to active/quiet.
// the values are ultimately required to be what the Atmel code is expecting as a param.
// register access routines immediately transform the Atmel value to boolean "active" for code.
// ------------------------------------------------------------------------------------------------
// note that because of these hardware conventions, software's interpretation of an analog value needs
// to ALSO resolve to the abstraction "active", when "whatever the sensor senses" is sensed.
// ------------------------------------------------------------------------------------------------
#define OFF  ((bool) LOW)
#define ON   ((bool) HIGH)
// ------------------------------------------------------------------------------------------------
#define ACTIVE OFF
#define QUIET  ON

#else

#define             SENSOR_PIN_DB       ((SENSOR_PIN_t) (99))
#define             SENSOR_PIN_IR       ((SENSOR_PIN_t) (99))

#define OFF  ((bool) HIGH)
#define ON   ((bool) LOW)
#define ACTIVE OFF
#define QUIET  ON
#endif  // not PLATFORM_MR_BLINKY2

#endif  // SENSORS_H