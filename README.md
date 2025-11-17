# Lab 09 Can Bus

## Activity 1

- The bus lines show that they are a differential pair between the two signals
- We also observed that TX of the transmitter corresponds to CANH and RX of the reciever corresponds to CANL

## Activity 2

### High priority with no delay

- When having no delay on a higher priority node, and a delay on the lower priority node, we observed that the high priority node starved the lower priority one. You can see this in our image below as D2 corresponds to the lower priority TX line, and D1 corresponds to the high priority's TX line.

![high level view of babbling node starving](./resources/high-starve-1.png)
This image shows that the high priority line starves the lower priority line.

![more zoomed in view of babbling node starving](./resources/low-starve-2.png)
This image shows a zoomed in view of the high priority line starving the lower priority. This shows that it is constantly transmitting.

### High priority with a 1 ms delay

Once we introduced a small delay into the higher priority node, it resolved our issue. A delay of 1 ms was enough. Below you can see our findings where the lower priority node was able to transmit every 500ms as that is the delay we set for it in our code.

![showing 1 ms delay solves the issue](./resources/1ms-delay-no-starve.png)
This image shows the timing of the lower priority tx. The delay is show on the second cursor.

![showing 1st cursor](./resources/first-tx-low.png)
This image shows a zoomed in view of the first cursor to prove that it transmits

![showing 2nd cursor](./resources/2nd-tx-low.png)
This image shows a zoomed in view of the second cursor to prove that it transmits
