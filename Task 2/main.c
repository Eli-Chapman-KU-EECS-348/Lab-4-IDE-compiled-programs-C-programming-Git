#include <stdio.h>

// Conversion Functions
float celsius_to_fahrenheit(float celsius)
{
    float fahrenheit;
    fahrenheit = (9.0f / 5.0f) * celsius + 32.0f;
    return fahrenheit;
}

float fahrenheit_to_celsius(float fahrenheit)
{
    float celsius;
    celsius = (5.0f / 9.0f) * (fahrenheit - 32.0f);
    return celsius;
}

float celsius_to_kelvin(float celsius)
{
    float kelvin;
    kelvin = celsius + 273.15f;
    return kelvin;
}

float kelvin_to_celsius(float kelvin)
{
    float celsius;
    celsius = kelvin - 273.15f;
    return celsius;
}

float fahrenheit_to_kelvin(float fahrenheit)
{
    float celsius;
    float kelvin;
    celsius = fahrenheit_to_celsius(fahrenheit);
    kelvin = celsius_to_kelvin(celsius);
    return kelvin;
}

float kelvin_to_fahrenheit(float kelvin)
{
    float celsius;
    float fahrenheit;
    celsius = kelvin_to_celsius(kelvin);
    fahrenheit = celsius_to_fahrenheit(celsius);
    return fahrenheit;
}

// Categorization function
void categorize_temperature(float celsius)
{
    if (celsius < 0.0f)
    {
        printf("\nTemperature Category: Freezing\n");
        printf("Weather Advisory: Wear a heavy coat and stay indoors if possible.\n");
    }
    else if (celsius >= 0.0f && celsius < 10.0f)
    {
        printf("\nTemperature Category: Cold\n");
        printf("Weather Advisory: Wear a jacket and warm clothing.\n");
    }
    else if (celsius >= 10.0f && celsius < 25.0f)
    {
        printf("\nTemperature Category: Comfortable\n");
        printf("Weather Advisory: No special precautions needed. Enjoy the weather!\n");
    }
    else if (celsius >= 25.0f && celsius < 35.0f)
    {
        printf("\nTemperature Category: Hot\n");
        printf("Weather Advisory: Stay hydrated and wear light clothing.\n");
    }
    else if (celsius >= 35.0f)
    {
        printf("\nTemperature Category: Extreme Heat\n");
        printf("Weather Advisory: Stay indoors, drink plenty of water, and avoid direct sunlight.\n");
    }
}

int main(void)
{
    float temperature_input;
    float temperature_celsius;
    float temperature_converted;
    int input_scale;
    int target_scale;
    int valid_input;

    while (1)
    {
        printf("Enter the temperature value: ");
        valid_input = scanf("%f", &temperature_input);

        if (valid_input != 1)
        {
            printf("Error: Invalid temperature value. Please enter a number.\n");
            while (getchar() != '\n')
                ;
            continue;
        }

        if (temperature_input == 0.0f)
        {
            printf("Exiting the program\n");
            break;
        }

        printf("\nSelect the input temperature scale:\n");
        printf("1. Fahrenheit\n");
        printf("2. Celsius\n");
        printf("3. Kelvin\n");
        printf("Enter your choice (1-3): ");
        valid_input = scanf("%d", &input_scale);

        if (valid_input != 1 || input_scale < 1 || input_scale > 3)
        {
            printf("Error: Invalid scale choice. Please enter 1, 2, or 3.\n");
            while (getchar() != '\n')
                ;
            continue;
        }

        printf("\nSelect the target temperature scale:\n");
        printf("1. Fahrenheit\n");
        printf("2. Celsius\n");
        printf("3. Kelvin\n");
        printf("Enter your choice (1-3): ");
        valid_input = scanf("%d", &target_scale);

        if (valid_input != 1 || target_scale < 1 || target_scale > 3)
        {
            printf("Error: Invalid scale choice. Please enter 1, 2, or 3.\n");
            while (getchar() != '\n')
                ;
            continue;
        }

        // Validate Kelvin cannot be negative
        if (input_scale == 3 && temperature_input < 0.0f)
        {
            printf("Error: Kelvin temperature cannot be negative. Please enter a valid Kelvin temperature.\n");
            continue;
        }

        // Validate not converting to the same scale
        if (input_scale == target_scale)
        {
            printf("Error: Input and target scales cannot be the same. Please choose different scales.\n");
            continue;
        }

        // Convert input to Celsius first
        if (input_scale == 1)
        {
            // Input is Fahrenheit
            temperature_celsius = fahrenheit_to_celsius(temperature_input);
        }
        else if (input_scale == 2)
        {
            // Input is already Celsius
            temperature_celsius = temperature_input;
        }
        else if (input_scale == 3)
        {
            // Input is Kelvin
            temperature_celsius = kelvin_to_celsius(temperature_input);
        }

        // Convert from Celsius to target
        if (target_scale == 1)
        {
            // Convert to Fahrenheit
            temperature_converted = celsius_to_fahrenheit(temperature_celsius);
            printf("\n%.2f°C = %.2f°F\n", temperature_celsius, temperature_converted);
        }
        else if (target_scale == 2)
        {
            // Convert to Celsius
            temperature_converted = temperature_celsius;
            printf("\nConverted Temperature: %.2f°C\n", temperature_converted);
        }
        else if (target_scale == 3)
        {
            // Convert to Kelvin
            temperature_converted = celsius_to_kelvin(temperature_celsius);
            printf("\n%.2f°C = %.2f K\n", temperature_celsius, temperature_converted);
        }

        // Categorize based on Celsius value
        categorize_temperature(temperature_celsius);

        printf("Enter 0 as the temperature value to exit.\n");
    }

    return 0;
}
