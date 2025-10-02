// ======================================================================
// \title  Thruster.cpp
// \author valedictorian101
// \brief  cpp file for Thruster component implementation class
// ======================================================================

#include "ThrusterSim/Components/Thruster/Thruster.hpp"

namespace Components {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

Thruster ::Thruster(const char* const compName) : ThrusterComponentBase(compName) {}

Thruster ::~Thruster() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void Thruster ::schedIn_handler(FwIndexType portNum, U32 context) {
    // Rate group input port
    // Activate on 1 hz signal

    if(this->thruster_state == FIRING){
        if(this->burn_time_remaining-- == 0){
            this->thruster_state = IDLE;
            this->log_ACTIVITY_HI_ThrusterStopped();
        } else{
            this->tlmWrite_BurnTimeRemaining_s(this->burn_time_remaining);
        }
    }
    
}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void Thruster ::TODO_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void Thruster ::ThrusterOn_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    if (this->thruster_state == OFF) {
        this->thruster_state = IDLE;
        this->log_ACTIVITY_HI_ThrusterPoweredOn();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
    
}

void Thruster ::ThrusterOFF_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    if (this->thruster_state != OFF) {
        this->thruster_state = OFF;
        this->log_ACTIVITY_HI_ThrusterPoweredOff();
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
        
    }
}

void Thruster ::FireThruster_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 duration) {
    // TODO
    if (this->thruster_state == IDLE) {
        this->thruster_state = FIRING;
        this->burn_time_remaining = duration;
        this->log_ACTIVITY_HI_ThrusterFired(duration);
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
        
    }
}    

void Thruster ::StopThruster_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    // TODO
    if (this->thruster_state == FIRING) {
        this->thruster_state = IDLE;
        this->burn_time_remaining = 0;
        this->log_ACTIVITY_HI_ThrusterStopped();
    } else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}    

}  // namespace Components
