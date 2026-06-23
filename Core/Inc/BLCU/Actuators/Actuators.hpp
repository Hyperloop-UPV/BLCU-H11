#pragma once

#include "BLCU/Data/Data.hpp"

class Actuators{

    struct NegatedPin
    {
        ST_LIB::DigitalOutputDomain::Instance* pin;
        NegatedPin() : pin(nullptr) {}
        NegatedPin(ST_LIB::DigitalOutputDomain::Instance& p) : pin(&p) {}
        void turn_on(){if(pin) pin->turn_off();}
        void turn_off(){if(pin) pin->turn_on();}
    };

    using DigitalOutputInstance = ST_LIB::DigitalOutputDomain::Instance;


    static inline DigitalOutputInstance* led_operational = nullptr;
    static inline DigitalOutputInstance* led_fault = nullptr;
    static inline DigitalOutputInstance* led_can = nullptr;

    static inline std::array<DigitalOutputInstance*, 6> boot_pins;
    static inline std::array<NegatedPin, 6> reset_pins;
    static inline Targets last_boot_target{};
public:
    static void init(std::array<DigitalOutputInstance*, 6> boot_pins_instances,
                     std::array<DigitalOutputInstance*, 6> reset_pins_instances,
                     DigitalOutputInstance& led_fault_instance,
                     DigitalOutputInstance& led_operational_instance,
                     DigitalOutputInstance& led_can_instance)
    {
        led_fault = &led_fault_instance;
        led_operational = &led_operational_instance;
        led_can = &led_can_instance;

        led_operational->turn_off();
        led_fault->turn_off();
        led_can->turn_off();

        boot_pins = boot_pins_instances;
        for(size_t i = 0; i < 6; ++i) {
            reset_pins[i] = NegatedPin(*reset_pins_instances[i]);
        }

        for( auto& boot_pin : boot_pins){
            boot_pin->turn_off();
        }

        for( auto& reset_pin : reset_pins){
            reset_pin.turn_off();
        }
    }

    static void send_to_boot(Targets target)
    {
        last_boot_target = target;
        boot_pins[static_cast<size_t>(target)]->turn_on();
        reset_pins[static_cast<size_t>(target)].turn_on();
        Scheduler::set_timeout(700*1000,[]() //700ms
        {
            reset_pins[static_cast<size_t>(last_boot_target)].turn_off();
            Scheduler::set_timeout(100*1000,[]() //100ms wait before releasing boot
            {
                boot_pins[static_cast<size_t>(last_boot_target)]->turn_off();
            });
        });
    }

    static void stop_booting(Targets target)
    {
        last_boot_target = target;
        boot_pins[static_cast<size_t>(target)]->turn_off();
        reset_pins[static_cast<size_t>(target)].turn_on();
        Scheduler::set_timeout(500*1000,[]() //500ms
        {
            reset_pins[static_cast<size_t>(last_boot_target)].turn_off();
        });

    }

    static void reset_all()
    {
        for( auto& reset_pin : reset_pins){
            reset_pin.turn_on();
        }

        Scheduler::set_timeout(500*1000,[]() //500ms
        {
            for( auto& reset_pin : reset_pins){
                reset_pin.turn_off();
            }
        });

        HAL_NVIC_SystemReset();
    }

    static void set_led_operational(bool state){
        if(state){
            led_operational->turn_on();
        }else{
            led_operational->turn_off();
        }
    }

    static void set_led_fault(bool state){
        if(state){
            led_fault->turn_on();
        }else{
            led_fault->turn_off();
        }
    }

    static void set_led_can(bool state){
        if(state){
            led_can->turn_on();
        }else{
            led_can->turn_off();
        }
    }




};