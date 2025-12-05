#include <stdio.h>
#include <pico/stdlib.h>
#include <hardware/pwm.h>

// Motor GPIO pins - VÉRIFIEZ CES VALEURS SELON VOTRE ROBOT
#define MOTOR_LEFT_PWM 14
#define MOTOR_LEFT_DIR 15
#define MOTOR_RIGHT_PWM 16
#define MOTOR_RIGHT_DIR 17

int main()
{
    stdio_init_all();
    
    // Setup GPIO pour moteurs
    gpio_init(MOTOR_LEFT_DIR);
    gpio_set_dir(MOTOR_LEFT_DIR, GPIO_OUT);
    gpio_init(MOTOR_RIGHT_DIR);
    gpio_set_dir(MOTOR_RIGHT_DIR, GPIO_OUT);
    
    // Setup PWM
    gpio_set_function(MOTOR_LEFT_PWM, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR_RIGHT_PWM, GPIO_FUNC_PWM);
    
    uint left_slice = pwm_gpio_to_slice_num(MOTOR_LEFT_PWM);
    uint right_slice = pwm_gpio_to_slice_num(MOTOR_RIGHT_PWM);
    
    pwm_set_wrap(left_slice, 1000);
    pwm_set_wrap(right_slice, 1000);
    pwm_set_enabled(left_slice, true);
    pwm_set_enabled(right_slice, true);
    
    printf("=== TEST MOTEURS SIMPLE ===\n");
    sleep_ms(2000);
    
    while(1)
    {
        // TEST MOTEUR GAUCHE SEUL
        printf("\n1. MOTEUR GAUCHE AVANT - 3s\n");
        gpio_put(MOTOR_LEFT_DIR, 1);  // Avant
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 400);
        gpio_put(MOTOR_RIGHT_DIR, 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(3000);
        
        // STOP
        printf("STOP\n");
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(2000);
        
        // TEST MOTEUR DROIT SEUL
        printf("\n2. MOTEUR DROIT AVANT - 3s\n");
        gpio_put(MOTOR_LEFT_DIR, 0);
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
        gpio_put(MOTOR_RIGHT_DIR, 1);  // Avant
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 400);
        sleep_ms(3000);
        
        // STOP
        printf("STOP\n");
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(2000);
        
        // TEST LES DEUX ENSEMBLE
        printf("\n3. LES DEUX MOTEURS AVANT - 3s\n");
        gpio_put(MOTOR_LEFT_DIR, 1);
        gpio_put(MOTOR_RIGHT_DIR, 1);
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 400);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 400);
        sleep_ms(3000);
        
        // STOP
        printf("STOP\n");
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(2000);
        
        // TEST MOTEUR GAUCHE ARRIERE
        printf("\n4. MOTEUR GAUCHE ARRIERE - 3s\n");
        gpio_put(MOTOR_LEFT_DIR, 0);  // Arrière
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 400);
        gpio_put(MOTOR_RIGHT_DIR, 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(3000);
        
        // STOP
        printf("STOP - Fin cycle\n\n");
        pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
        pwm_set_chan_level(right_slice, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
        sleep_ms(5000);
    }
    
    return 0;
}
