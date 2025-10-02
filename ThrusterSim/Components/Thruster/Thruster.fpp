module Components {
    @ Handler for Thruster Component
    active component Thruster {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port
        @ TODO
        async command TODO opcode 0
        sync input port schedIn: Svc.Sched

        # -----------------------------------------------------------------------------------------------------
        # Commands
        # --------------------------------------------------------------------------------------------------------
        @ Command Turns the Thruster to IDLE  must be in OFF state
        async command ThrusterOn

        @ Command Turns the Thruster OFF
        async command ThrusterOFF

        @ Command sets the thruster state to FIRING for a given duration in ms
        async command FireThruster(duration: U32) 

        @ Command ABORTS FIRING state and returns to Idle
        async command StopThruster

        # ----------------------------------------------------->
        # Events
        # -------------------------------------------------------------------------------------------->

        @ Event triggered when thruster is turned on
        event ThrusterPoweredOn severity activity high format "Thruster On"

        @ Event triggered when the thruster is turned off
        event ThrusterPoweredOff severity activity high format "Thruster Off"

        @ Event triggered when the thruster is fired
        event ThrusterFired(duration: U32)  severity activity high format "Thruster Fired, duration = {}ms"

        @ Event triggered when the thruste is manually commanded to stop firing
        event ThrusterStopped severity activity high format "Thruster Stopped"

        @ Event triggered when the thruster fire completes by exceeding duration
        event ThrusterBurnComplete severity activity high format "Thruster Burn Complete"

        @ Event triggered when commands are sent in the wrong state
        event ThrusterError(error_msg: string size 80) severity activity high format "Thruster Error: {}"

        telemetry BurnTimeRemaining_s: U32
        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut

        @ Port for sending events to downlink
        event port logOut

        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

    }
}
