<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:023E8A,100:48CAE4&height=200&section=header&text=Virtual%20Doctor%20Robot&fontSize=44&fontColor=ffffff&desc=Contactless%20care%20during%20the%20pandemic&descAlignY=72&descSize=18&animation=fadeIn" width="100%" alt="Virtual Doctor Robot banner"/>

### 🩺 The doctor stays safe. The patient still gets seen — and gets their medicine.

![ESP8266](https://img.shields.io/badge/NodeMCU%20ESP8266-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00878F?style=for-the-badge&logo=arduino&logoColor=white)
![Blynk](https://img.shields.io/badge/Blynk%20IoT-23C48E?style=for-the-badge)
![SolidWorks](https://img.shields.io/badge/SolidWorks-DA291C?style=for-the-badge&logo=dassaultsystemes&logoColor=white)
![Laser cut](https://img.shields.io/badge/Laser--cut%20body-6C757D?style=for-the-badge)

![Award](https://img.shields.io/badge/🥇%201st%20Prize-Pioneer%20National%20Event-gold?style=flat-square)
![Place](https://img.shields.io/badge/KLE%20College%20of%20Engg.%20%26%20Tech.-2021--22-023E8A?style=flat-square)
![Team](https://img.shields.io/badge/team-4%20members%20%7C%20team%20lead-blueviolet?style=flat-square)

</div>

---

## 📌 At a glance

> During COVID-19, every bedside visit put doctors at risk. The **Virtual Doctor Robot** goes in their place: it **drives to the patient**, opens a **drawer with the right medicine**, and carries a **tablet on a rotating mast** so doctor and patient can talk face to face over a video call — all controlled from a phone.

<div align="center">
<table>
<tr>
<td align="center" width="50%"><img src="media/doc-hero.jpg" alt="Finished Virtual Doctor Robot with illuminated drawers and tablet mast"/><br/><sub><b>The finished robot</b></sub></td>
<td align="center" width="50%"><img src="media/doc-exhibition.jpg" alt="Virtual Doctor Robot at a project exhibition"/><br/><sub><b>On display at a project exhibition</b></sub></td>
</tr>
</table>
</div>

| 🗓️ Built | 👥 Team | 🧠 My role | 🏆 Result |
|:---:|:---:|:---:|:---:|
| 2021 – 2022 | 4 students | **Team lead** | 1st Prize, Pioneer National-Level Technical Event |

---

## 📑 Contents

- [The problem](#-the-problem)
- [What it does](#-what-it-does)
- [How it works](#-how-it-works)
- [From sketch to robot](#-from-sketch-to-robot)
- [Hardware](#-hardware)
- [Code](#-code)
- [PCB (Blynk-only version)](#-pcb-blynk-only-version)
- [Repository map](#-repository-map)
- [What I learned](#-what-i-learned)

---

## 🎯 The problem

In isolation wards, every visit means protective gear, exposure risk and time. Patients still need to see a doctor and receive medicine on schedule.

**Goal:** a low-cost robot that lets a doctor **see, talk to and hand medicine to** a patient without entering the room.

---

## ✨ What it does

<table>
<tr>
<td width="33%" align="center" valign="top">

### 🚗 Drives to the bed
A **four-wheel mobile base** steered remotely from the phone.

</td>
<td width="33%" align="center" valign="top">

### 💊 Delivers medicine
**Actuator-controlled drawers** open one at a time — contactless hand-over.

</td>
<td width="33%" align="center" valign="top">

### 📹 Video consultation
A tablet on a **360° rotating mast** carries a live doctor–patient video call.

</td>
</tr>
<tr>
<td width="33%" align="center" valign="top">

### 📱 One app
Driving and the drawers run from a **Blynk dashboard**.

</td>
<td width="33%" align="center" valign="top">

### 🔘 Works offline too
Physical switches still control every relay if Wi-Fi drops.

</td>
<td width="33%" align="center" valign="top">

### 💡 Easy to spot
Illuminated base and a glowing green cross on the mast.

</td>
</tr>
</table>

---

## 🔄 How it works

```mermaid
flowchart LR
    D[🩺 Doctor phone] <-->|Wi-Fi| B[(Blynk Cloud)]
    B <--> N1[NodeMCU 1<br/>drive]
    B <--> N2[NodeMCU 2<br/>drawers]
    N1 --> R1[4-ch relay] --> M[4 × DC wheel motors]
    N2 --> R2[Relays] --> A[Drawer actuators]
    SW[🔘 Manual switches] --> N1 & N2
    T[📱 Tablet on 360° mast] <-->|video call| D
```

Each NodeMCU keeps the app and the relays **in sync**: it checks the Blynk connection every 3 seconds, pushes the real relay states back to the app, and shows Wi-Fi status on an LED. If the connection is lost, the manual switches keep working.

---

## 🛠️ From sketch to robot

<table>
<tr>
<td width="25%" align="center"><img src="media/doc-build.jpg" alt="Foam-board mock-up"/><br/><b>① Mock-up</b><br/><sub>Full-size foam-board model to test proportions</sub></td>
<td width="25%" align="center"><img src="media/doc-cad-tower.jpg" alt="SolidWorks model of the drawer tower"/><br/><b>② CAD</b><br/><sub>Drawer tower and base modelled in SolidWorks</sub></td>
<td width="25%" align="center"><img src="media/doc-cad-base.jpg" alt="Laser-cut part layout"/><br/><b>③ Laser-cut parts</b><br/><sub>Every panel exported as DXF</sub></td>
<td width="25%" align="center"><img src="media/doc-hero.jpg" alt="Finished robot"/><br/><b>④ Finished robot</b><br/><sub>Assembled, wired and lit</sub></td>
</tr>
</table>

<details>
<summary><b>▶ More CAD views</b></summary>

<table>
<tr>
<td width="50%"><img src="media/doc-cad-top.jpg" alt="Top plate CAD"/></td>
<td width="50%"><img src="media/doc-cad-frame.jpg" alt="Frame part CAD"/></td>
</tr>
</table>

</details>

**Body parts in [`dxf Files/`](dxf%20Files):** base panels · drawer fronts, sides and supports · tripod mast stand · the green cross · front and rear body panels.

---

## 🔌 Hardware

| Subsystem | Components |
|---|---|
| 🧠 **Controllers** | NodeMCU (ESP8266) boards · Arduino |
| ⚡ **Switching** | 4- and 8-channel relay modules · manual override switches |
| 🧩 **Main PCB** | Custom KiCad board: 2 × NodeMCU + 4 × 4-channel relay modules, Blynk-only ([`pcb/`](pcb)) |
| 🏎️ **Drive** | 4 × DC geared motors, relay-switched |
| 💊 **Drawers** | Actuator-driven medicine drawers |
| 📹 **Telepresence** | Tablet on a 360° rotating mast |
| 💡 **Lighting** | LED-lit base and cross |
| 🏗️ **Body** | Laser-cut panels from DXF drawings |

---

## 💻 Code

| File | Runs on | Does |
|---|---|---|
| [`4_MOTORS_BY_RELAY.ino`](4_MOTORS_BY_RELAY.ino) | NodeMCU | Four relays for the wheel motors (`V9`–`V12`) |
| [`8 relay.ino`](8%20relay.ino) | NodeMCU | Four relays (`V5`–`V8`) for the drawers, with manual-switch fallback |

```cpp
void checkBlynkStatus() {              // every 3 s
  if (Blynk.connected()) {
    Blynk.virtualWrite(VPIN_BUTTON_1, toggleState_1);   // keep app in sync
  }
}

BLYNK_WRITE(VPIN_BUTTON_1) {           // app button → relay
  toggleState_1 = param.asInt();
  digitalWrite(RelayPin1, toggleState_1);
}
```

<details>
<summary><b>▶ How to run it</b></summary>

1. Install the **ESP8266 board package** and the **Blynk** library in the Arduino IDE
2. Enter **your own** Blynk auth token and Wi-Fi name/password in each sketch
3. Upload one sketch to each NodeMCU and wire the relays as defined at the top of the file
4. Add buttons on the matching virtual pins in the Blynk app

</details>

---

## 🧩 PCB (Blynk-only version)

A custom main board designed in **KiCad 10** that replaces the hand-wired electronics. Two NodeMCUs and four 4-channel relay modules plug into it, so the robot can be rebuilt at any time without loose wiring.

> ⚠️ **This PCB has no manual buttons.** The robot is operated **only from the Blynk app**, using the PCB-specific code in [`pcb/firmware/Blynk_8_relay_PCB`](pcb/firmware/Blynk_8_relay_PCB/Blynk_8_relay_PCB.ino). The original sketches above ([`4_MOTORS_BY_RELAY.ino`](4_MOTORS_BY_RELAY.ino), [`8 relay.ino`](8%20relay.ino)) are for the first hand-wired build with manual switches and use different pins, so they do **not** match this board.

<div align="center">
<table>
<tr>
<td align="center" width="50%"><img src="pcb/images/pcb-3d-top.png" alt="3D view of the PCB from the top"/><br/><sub><b>3D view</b></sub></td>
<td align="center" width="50%"><img src="pcb/images/pcb-3d-angle.png" alt="3D view of the PCB at an angle"/><br/><sub><b>3D view with terminals and headers</b></sub></td>
</tr>
<tr>
<td align="center" width="50%"><img src="pcb/images/pcb-layout.png" alt="PCB layout in KiCad"/><br/><sub><b>Layout and routing</b></sub></td>
<td align="center" width="50%"><img src="pcb/images/pcb-render.png" alt="Top render of the PCB"/><br/><sub><b>Top render</b></sub></td>
</tr>
</table>

<img src="pcb/images/schematic.png" alt="Schematic of the PCB" width="100%"/>
<sub><b>Schematic</b></sub>
</div>

### What is on the board

| Ref | Part | Connects to |
|---|---|---|
| U1, U2 | NodeMCU ESP8266 on female headers (fits **Amica** and **LoLin**) | — |
| J1–J4 | 1×6 headers | Relay modules 1–4 (GND · IN1–IN4 · VCC) |
| J5 | 2-pin screw terminal | 12 V battery |
| J6 / J7 | 2-pin screw terminals | Buck converter IN (12 V) / OUT (5 V) |
| J8–J11 | 4-pin screw terminals | +12 V / GND for the relay contacts (motors, lights, fans) |
| C1 | 470 µF | 5 V supply smoothing |

### Pin map and Blynk buttons

Each NodeMCU drives **two 4-channel relay modules (8 relays)** — `D0`–`D3` → module A `IN1`–`IN4`, `D4`–`D7` → module B `IN1`–`IN4`. In the app, buttons `V1`–`V8` switch relays `K1`–`K8`.

| Relay | Pin | NodeMCU 1 (`NODE 1`) | NodeMCU 2 (`NODE 2`) |
|:---:|:---:|---|---|
| K1 / K2 | D0 / D1 | Left wheel motors CW / CCW | Drawer 1 open / close |
| K3 / K4 | D2 / D3 | Right wheel motors CW / CCW | Drawer 2 open / close |
| K5 / K6 | D4 / D5 | Tablet mast CW / CCW | Drawer 3 open / close |
| K7 / K8 | D6 / D7 | LED lights / cooling fans | Drawer 4 open / close |

The firmware never switches both directions of one motor on together, and it stops all motors if the Blynk connection is lost.

**Motor wiring (two relays per motor):** NO of both relays → +12 V, NC of both → GND, COM of the first → motor +, COM of the second → motor −.

### Build notes

1. Set the buck converter to **5.0 V** before plugging in the NodeMCUs.
2. Use a polarised battery plug and an **inline fuse** — the board has no reverse-polarity protection.
3. In [`Blynk_8_relay_PCB.ino`](pcb/firmware/Blynk_8_relay_PCB/Blynk_8_relay_PCB.ino), set `NODE` to `1` or `2`, enter that NodeMCU's own Blynk auth token and your Wi-Fi, and upload.
4. In the Blynk app, add eight buttons on `V1`–`V8` (**Switch** mode, OFF = 0, ON = 1) for each NodeMCU.

Open [`pcb/doctor_robot_B.kicad_pro`](pcb/doctor_robot_B.kicad_pro) in KiCad 10 — the custom NodeMCU footprint, symbols and the Technolkar logo are included, so the project opens complete after cloning.

---

## 🗂️ Repository map

```
📦 Virtual-Doctor-Robot-
 ┣ 📜 4_MOTORS_BY_RELAY.ino   ← wheel motors via relays
 ┣ 📜 8 relay.ino             ← drawer relays, manual-switch fallback
 ┣ 📂 dxf Files               ← laser-cut body, drawers, mast and cross
 ┣ 📂 media                   ← photos and CAD views used in this README
 ┣ 📂 pcb                     ← KiCad main board (Blynk-only) + its firmware and images
 ┃ ┣ 📂 firmware/Blynk_8_relay_PCB  ← code for this PCB (8 relays per NodeMCU)
 ┃ ┗ 📂 images
 ┗ 📘 README.md
```

---

## 🧠 What I learned

- 🩺 **Designing for a real problem** under real constraints — a pandemic, a student budget and a deadline
- 🧱 **Prototype first** — a foam-board mock-up saved us from cutting the wrong parts
- 📐 **CAD to laser cutter** — a full body from DXF drawings
- 👥 **Leading a team of four** to a national first prize

---

<div align="center">

### 👋 Built by **Ajay Arjun Mannolkar**
M.Sc. Mechatronics & Cyber-Physical Systems · THD Deggendorf

[![Portfolio](https://img.shields.io/badge/Portfolio-technolkar.github.io-023E8A?style=for-the-badge&logo=githubpages&logoColor=white)](https://technolkar.github.io)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-ajaymannolkar-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/ajaymannolkar)
[![YouTube](https://img.shields.io/badge/YouTube-TECHNOL%20KAR-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/@TechnolkarInnovations)

⭐ *If this project inspired you, give it a star!*

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:48CAE4,100:023E8A&height=100&section=footer" width="100%"/>

</div>
