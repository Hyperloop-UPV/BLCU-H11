#include "BLCU/BLCU.hpp"

void BLCU::start(){
    initialize_protections();
    Comms::start();
    BTFTP::start();

    BLCU_State_Machine.start();


    Scheduler::register_task(1'000, [](){
        BLCU_State_Machine.check_transitions();
    });

    fdcan = FDCAN::inscribe<
			CANBitRatesSpeed::CAN_1_Mbit,    
			CANFormat::CAN_FDCAN_FORMAT,                
			CANIdentifier::CAN_29_BIT_IDENTIFIER,      
			CANMode::CAN_MODE_NORMAL              
		>(FDCAN::fdcan1);
    FDCAN::start();
	FDCB::set_up(fdcan);
}

void BLCU::update(){
    current_state_blcu = BLCU_State_Machine.get_current_state();
    current_operational_state_blcu = Operational_State_Machine.get_current_state();
}

void BLCU::initialize_protections(){
    // Protections are now defined statically via BLCU_Protections namespace and passed into ST_LIB::Board.
    // The FaultPolicy handles state machine linking automatically on fault.
}

void BLCU::finish_write_read_order(bool error_okey){
	BTFTP::off();
		if(error_okey==false){
			programming_error = true;
			return;
		}else{
            flag_bootloader_finish = true;
            return;
		}

}
