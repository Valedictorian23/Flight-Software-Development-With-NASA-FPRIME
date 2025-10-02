// ======================================================================
// \title  Thruster.hpp
// \author valedictorian101
// \brief  hpp file for Thruster component implementation class
// ======================================================================

#ifndef Components_Thruster_HPP
#define Components_Thruster_HPP

#include "ThrusterSim/Components/Thruster/ThrusterComponentAc.hpp"

namespace Components {

class Thruster final : public ThrusterComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    //! Construct Thruster object
    Thruster(const char* const compName  //!< The component name
    );

    //! Destroy Thruster object
    ~Thruster();
    enum ThrusterState {
        OFF = 0,   //!< Thruster is off
        IDLE = 1,  //!< Thruster is on but not firing
        FIRING = 2 //!< Thruster is firing
    };
    ThrusterState thruster_state = OFF; //!< Current state of the thruster

    U32 burn_time_remaining = 0; //!< Time remaining for the thruster to burn in seconds

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------

    //! Handler implementation for schedIn
    void schedIn_handler(FwIndexType portNum,  //!< The port number
                         U32 context           //!< The call order
                         ) override;

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------

    //! Handler implementation for command TODO
    //!
    //! TODO
    void TODO_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                         U32 cmdSeq            //!< The command sequence number
                         ) override;

    //! Handler implementation for command ThrusterOn
    //!
    //! Command Turns the Thruster to IDLE  must be in OFF state
    void ThrusterOn_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                               U32 cmdSeq            //!< The command sequence number
                               ) override;

    //! Handler implementation for command ThrusterOFF
    //!
    //! Command Turns the Thruster OFF
    void ThrusterOFF_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                U32 cmdSeq            //!< The command sequence number
                                ) override;

    //! Handler implementation for command FireThruster
    //!
    //! Command sets the thruster state to FIRING for a given duration in ms
    void FireThruster_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                 U32 cmdSeq,           //!< The command sequence number
                                 U32 duration) override;

    //! Handler implementation for command StopThruster
    //!
    //! Command ABORTS FIRING state and returns to Idle
    void StopThruster_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                 U32 cmdSeq            //!< The command sequence number
                                 ) override;
};

}  // namespace Components

#endif
