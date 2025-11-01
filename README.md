# Mesh Beacon Module

A Beacon Module for inclusion in Meshtastic firmware that provides automated responses to text messages received over radio. This module implements a command-response system for Meshtastic devices.

## Features

- Automatic response to predefined commands
- Built-in command set for basic information and status
- Signal strength reporting
- Safe message handling with buffer protection
- Compatible with Meshtastic's module system

## Available Commands

The module responds to the following commands:
- `/info` - Welcome message
- `/help` - Lists all available commands
- `/about` - Information about the project
- `/status` - Current node status
- `/signal` - Reports the SNR and RSSI values of the received message

## Installation

1. Clone this repository into your Meshtastic-device project's `src/modules` directory:
   ```bash
   cd path/to/meshtastic-device/src/modules
   git clone https://github.com/jkpg-mesh/mesh-beacon-Module.git
   ```

2. The module should be automatically detected and included in your Meshtastic build system.

Note: No additional configuration is required in the variant files for basic usage.

If you copied only parts of this repository (for example you copied `ReplyBeaconModule.cpp`/`.h` but not the provided `Modules.cpp`), you will need to integrate the module registration/instantiation code into your Meshtastic project's `src/modules/Modules.cpp`. The `Modules.cpp` in this repo shows the pattern used to create the module instance and register it with the Meshtastic services; copy the relevant lines (module pointer, construction/creation, and any `addModule`/`addService` calls) into your project's `Modules.cpp` so the module is instantiated at runtime.

## Usage

Once installed and compiled into your Meshtastic firmware:

1. The module automatically listens for incoming text messages
2. When a recognized command is received, it automatically sends a response
3. All commands start with a forward slash (/)
4. The module maintains the mesh network's functionality while providing automated responses

## Development

This module is built using the Meshtastic Module API and follows the single-port module pattern. It:
- Inherits from `SinglePortModule`
- Implements the text message port (`meshtastic_PortNum_TEXT_MESSAGE_APP`)
- Uses safe string handling for embedded systems
- Provides debug logging when enabled

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## License

This project is licensed under the GNU General Public License v3.0 - see the [LICENSE](LICENSE) file for details.

The GNU General Public License is a free, copyleft license for software and other kinds of works. This license ensures that:
- The software is free to use, modify, and distribute
- Any modifications must be released under the same license
- Source code must be made available when the software is distributed

For the full license text, please see the [GNU GPL v3.0](https://www.gnu.org/licenses/gpl-3.0.en.html).

## Credits

- Based on the [Meshtastic Module API](https://meshtastic.org/docs/development/device/module-api/)
- Developed by JohanV
- Part of the jkpg-mesh community project

## Support

For questions and support:
- Visit [jkpg-mesh.se](https://jkpg-mesh.se)
- Create an issue in this repository
- Contact the Meshtastic community

## Important Notes

### Compatibility
This module is designed to work with the Meshtastic firmware. Please ensure you are using a compatible version of the Meshtastic firmware when integrating this module into your project.

### Disclaimer
While this module has been developed following Meshtastic's module API guidelines and best practices, it is provided "as is" without warranty of any kind, express or implied. The developers assume no liability for any damages or issues that may arise from its use. Users are advised to thoroughly test the module in their specific environment before deploying in production scenarios.  Additional this code has not been extensivly tested. and the creator therfore takes no responsability of liability.