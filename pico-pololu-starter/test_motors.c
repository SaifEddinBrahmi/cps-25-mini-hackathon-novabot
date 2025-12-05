#include <stdio.h>
#include <pico/stdlib.h>
#include <hardware/pwm.h>

// Motor GPIO pins
#define MOTOR_LEFT_PWM 14
#define MOTOR_LEFT_DIR 15
#define MOTOR_RIGHT_PWM 16
#define MOTOR_RIGHT_DIR 17

// PWM Configuration
#define PWM_FREQ 20000  // 20 kHz
#define PWM_TOP 1000    // PWM counter top

uint left_slice_num;
uint right_slice_num;

void setup_motors()
{
    // Configure left motor PWM
    gpio_set_function(MOTOR_LEFT_PWM, GPIO_FUNC_PWM);
    left_slice_num = pwm_gpio_to_slice_num(MOTOR_LEFT_PWM);
    
    // Configure right motor PWM
    gpio_set_function(MOTOR_RIGHT_PWM, GPIO_FUNC_PWM);
    right_slice_num = pwm_gpio_to_slice_num(MOTOR_RIGHT_PWM);
    
    // Set PWM frequency
    float divider = (float)clock_get_hz(clk_sys) / (PWM_FREQ * PWM_TOP);
    
    // Configure left motor
    pwm_set_clkdiv(left_slice_num, divider);
    pwm_set_wrap(left_slice_num, PWM_TOP - 1);
    pwm_set_chan_level(left_slice_num, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
    pwm_set_enabled(left_slice_num, true);
    
    // Configure right motor
    pwm_set_clkdiv(right_slice_num, divider);
    pwm_set_wrap(right_slice_num, PWM_TOP - 1);
    pwm_set_chan_level(right_slice_num, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), 0);
    pwm_set_enabled(right_slice_num, true);
    
    // Configure direction pins
    gpio_init(MOTOR_LEFT_DIR);
    gpio_set_dir(MOTOR_LEFT_DIR, GPIO_OUT);
    gpio_init(MOTOR_RIGHT_DIR);
    gpio_set_dir(MOTOR_RIGHT_DIR, GPIO_OUT);
    
    printf("Motors initialized!\n");
}

void set_motor(bool is_left, int16_t speed)
{
    // Limit speed -255 to 255
    if (speed > 255) speed = 255;
    if (speed < -255) speed = -255;
    
    // Invert right motor (wired backwards)
    if (!is_left) {
        speed = -speed;
    }
    
    bool forward = (speed >= 0);
    uint16_t duty = abs(speed);
    uint16_t pwm_level = (duty * PWM_TOP) / 255;
    
    if (is_left)
    {
        gpio_put(MOTOR_LEFT_DIR, forward);
        pwm_set_chan_level(left_slice_num, pwm_gpio_to_channel(MOTOR_LEFT_PWM), pwm_level);
    }
    else
    {
        gpio_put(MOTOR_RIGHT_DIR, forward);
        pwm_set_chan_level(right_slice_num, pwm_gpio_to_channel(MOTOR_RIGHT_PWM), pwm_level);
    }
}

int main()
{
    stdio_init_all();
    setup_motors();
    
    printf("Test Motors - Simple\n");
    sleep_ms(2000);
    
    while (1)
    {
        // Test 1: Avancer vitesse 100
        printf("AVANT vitesse 100\n");
        set_motor(true, 100);   // Gauche avant
        set_motor(false, 100);  // Droit avant
        sleep_ms(3000);
        
        // Arrêt
        printf("STOP\n");
        set_motor(true, 0);
        set_motor(false, 0);
        sleep_ms(2000);
        
        // Test 2: Avancer vitesse 150
        printf("AVANT vitesse 150\n");
        set_motor(true, 150);
        set_motor(false, 150);
        sleep_ms(3000);
        
        // Arrêt
        printf("STOP\n");
        set_motor(true, 0);
        set_motor(false, 0);
        sleep_ms(2000);
        
        // Test 3: Reculer vitesse 100
        printf("ARRIERE vitesse 100\n");
        set_motor(true, -100);
        set_motor(false, -100);
        sleep_ms(3000);
        
        // Arrêt
        printf("STOP\n");
        set_motor(true, 0);
        set_motor(false, 0);
        sleep_ms(2000);
        
        // Test 4: Tourner droite
        printf("TOURNER DROITE\n");
        set_motor(true, 100);   // Gauche avant
        set_motor(false, -100); // Droit arrière
        sleep_ms(2000);
        
        // Arrêt
        printf("STOP\n");
        set_motor(true, 0);
        set_motor(false, 0);
        sleep_ms(2000);
        
        // Test 5: Tourner gauche
        printf("TOURNER GAUCHE\n");
        set_motor(true, -100);  // Gauche arrière
        set_motor(false, 100);  // Droit avant
        sleep_ms(2000);
        
        // Arrêt final
        printf("STOP - Fin cycle\n");
        set_motor(true, 0);
        set_motor(false, 0);
        sleep_ms(5000);
    }
    
    return 0;
}
