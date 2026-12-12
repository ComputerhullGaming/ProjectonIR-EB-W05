# ProjectonIR-EB-W05
A quick way to control your Epson EB-W05 projector using an Arduino UNO and an IR diode. Might potentially work with some other model that uses the same Epson 2181788 remote.
I do not claim any ownership to this project's code and IR mapping resources. Both of those tasks were done using AI, The project's code is based on a sample file that has been changed and adapted using ChatGPT to match what I required. The IR codes are searched and gathered from internet using Google Gemini. Therefore sadly can not quote the sources as I have no idea where those came from.

The wiring is simple. Project presents an Arduino UNO which has digital pin 10 connected to a 220 ohm resistor which connects to a "TSAL 5mm IR 940nm 150mA 17deg" IR diode. The anode (minus/ground) of the diode is connected directly to the ground pin of the Arduino UNO. Not really rocket science, huh?
Currently that means it is not driving that LED to it's maximum, but it was plenty for me, especially on close enough range to the projector.

If you test this with other projector models, let me know what works and what does not. That's interesting to everybody here and potentially useful in the future for anyone that happens to own the given models.

In short, don't credit me. I don't own anything here aside from the hardware and the time I spent on testing the various codes and functions.
If it helps you with your projects, I am very glad that someone else found a use for it too.
Cheers, happy tinkering
