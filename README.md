# TabNav
This Project uses a KY-040 Encoder and ESP32S3 to work as a Tab Navigator.  
It uses pretty basic browser hotkeys that work across Chrome and Firefox (at least on Windows).  
Because of that it also works with many Desktop-Web-Apps like Visual Studio Code.

## Controls
Rotate left / right -> Go one Tab to the left / right  
Press Button -> Close current Tab  
Press and hold button -> Exit the entire browser

## Setup
- Check that the pin assignments in the code match the way you connected the Encoder and ESP
- Inside Ardinos Tools Tab set the USB Mode to "USB OTG"
- If you ever want to reprogram your ESP afterwards you'll also have to set the Upload Mode to "USB OTG"