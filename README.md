# ZX/TS Simulator
This is an Arduino Mega shield that can both simulate a device plugged into a ZX81 expansion port, and also to simulate the bus from a ZX81.

Basically it's a test harness that handles the address, data, and control signals. There's an associated shield that plugs into an Arduino Mega.

The code was originally written to test my ZX81 by replacing the Z80 to test the RAM, dump the ROM, and exercise the ULA.

The board was created as an expansion port device (peripheral) to exercise and standup my implementation of Wilf Ritger's ZX97. Since then I've tweaked it to be the ZX81 itself (host), and it's been used to burn flash chips (before I had the TL866), also used it in the early designs of my [ZXPrinterLibrary](https://github.com/ohnosec/ZXPrinterLibrary) as can be see in the code for the [ZXPrinterTester](https://github.com/ohnosec/ZXPrinterTester).

The shield was designed as a peripheral device to plug into the ZX81 expansion port. However, I rerouted some signals, and dremeled in a slot so it could be used as a host.

The code is written in Arduino and uploaded as I found it. There's code missing from some of it's incarnations, this was the first version I found.

Here's the original shield plugged into a Arduino Mega as a peripheral device. Note that I had to move the Mega's USB port since the PCB design didn't give enough room for the USB cable...sigh.

![Peripheral](docs/peripheral.jpeg)

Here's it as a host. Note not too many bodge wires since most signals are IO and the Mega just flips the outputs to inputs. The wires at the top are to provide external 5V and 9V from a bench power supply.

![HostTop](docs/hosttop.jpeg)
![HostTop](docs/hostbottom.jpeg)

And finally here's the flash programmer.

![HostTop](docs/programmer.jpeg)
