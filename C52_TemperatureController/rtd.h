// Header file for RTD temperature conversion
#ifndef RTD_H
#define RTD_H

/**
 * @brief Converts a 12-bit ADC value to a temperature in Celsius.
 *
 * This implementation uses a simplified linear approximation for the conversion.
 * It assumes the RTD and its conditioning circuit produce a voltage that is
 * roughly linear with temperature in the operating range.
 *
 * @param adc_value The 12-bit raw value from the ADC (0-4095).
 * @return The calculated temperature as an integer value.
 */
int rtd_get_temperature(unsigned int adc_value);

#endif // RTD_H
