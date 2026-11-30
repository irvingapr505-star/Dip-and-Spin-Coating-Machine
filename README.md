# Dip & Spin Coating Machine

**A compact, programmable, 3D-printed laboratory instrument for dip coating and spin coating.**

Developed by **Irving Alejandro Pérez Roque** at the Faculty of Mechanical and Electrical Engineering (FIME), Universidad Autónoma de Nuevo León (UANL), Mexico. Development began in November 2024; a functional prototype was documented in May 2025.

[Project demonstration (YouTube)](https://youtu.be/cTqri8dm-BA)

- [Additional Machine Demonstration (YouTube)](https://youtube.com/shorts/Ae6yue6FPyg)

| Completed prototype with internal LED lighting | Assembled benchtop machine |
| :---: | :---: |
| <img src="images/prototype-illuminated.jpg" alt="Completed prototype with internal LED lighting" width="350"> | <img src="images/prototype-desktop.jpg" alt="Assembled benchtop machine" width="350"> |

## Contents

- [Background](#background)
- [Applications](#applications)
- [Project overview](#project-overview)
- [Technical specifications](#technical-specifications)
- [Operating principle](#operating-principle)
- [Mechanical design](#mechanical-design)
- [Electronics and control](#electronics-and-control)
- [Firmware and user interface](#firmware-and-user-interface)
- [Manufacturing and assembly](#manufacturing-and-assembly)
- [Development and testing](#development-and-testing)
- [Technical drawings](#technical-drawings)
- [Project status and future improvements](#project-status-and-future-improvements)
- [References and credits](#references-and-credits)
- [Authorship and licensing](#authorship-and-licensing)

## Background

Coating machines deposit thin layers of liquid formulations onto solid substrates under controlled conditions. **Dip coating** involves immersing a substrate in a liquid bath, withdrawing it at a controlled speed and allowing excess liquid to drain and the film to dry. **Spin coating** involves dispensing liquid onto a substrate and rotating it rapidly so that the liquid spreads across the surface. Withdrawal speed, solution properties, rotational speed and processing time influence film formation.

## Applications

These techniques are useful in materials research, polymer and sol-gel processing, optical films, sensor development, functional electrode coatings and small-scale surface finishing. Potential research applications include coatings for prostheses and implants, conductive films on glass and corrosion-resistant coatings. These are intended application areas, not claims of medical approval or experimentally validated coating performance.

## Project overview

The machine combines two coating processes in a single benchtop device. Its purpose is to reduce the need for separate laboratory machines while offering programmable motion, a touchscreen interface and an enclosed work area. A removable spin-coating module shares the same working area as the dip-coating platform.

The enclosure is primarily made from 3D-printed PLA+ and transparent acrylic panels. A hinged front door provides access to the sample, and LED lighting improves visibility. The lower compartment houses the electronics and power supply. The mechanical structure uses M3 screws and knurled brass threaded inserts.

<p align="center"><img src="images/cad-isometric.jpg" alt="SolidWorks model of the combined coating machine" width="500"></p>
<p align="center"><em>SolidWorks model of the combined coating machine</em></p>

### Main features

- Automated dip coating with adjustable immersion and withdrawal parameters.
- Removable spin-coating module with a brushless motor and liquid collection container.
- Adjustable substrate holder with horizontal and vertical positioning.
- Touchscreen menu with automatic, manual and homing modes.
- Transparent enclosure, front access door and internal and lower LED lighting.
- Modular construction using accessible hardware and FDM-printed parts.

## Technical specifications

| Parameter | Documented prototype specification |
| --- | --- |
| Coating methods | Dip coating and spin coating |
| Vertical travel | Up to 150 mm |
| Linear positioning | Reported as up to 0.1 mm; independent accuracy/repeatability data not provided |
| Spin speed | Up to approximately 2,500 RPM, as reported |
| Main DC power supply | 12 V, 5 A (60 W nominal) |
| Input power | Standard AC outlet; initial design specifies 127 V AC |
| Linear actuator | NEMA 17 stepper motor, T8 lead screw and brass nut |
| Linear guides | Two 8 mm steel rods and linear ball bearings |
| Spin actuator | Brushless DC motor and ESC |
| Interface | Touchscreen TFT; final component list specifies 4.5 in |
| Structural material | eSUN PLA+; PETG for selected adjustment components |
| Fasteners | M3 screws and knurled brass inserts |
| Prototype component cost | Approximately MXN 5,000 (reported in 2025; not a current quotation) |

Overall dimensions, total mass, actual spindle speed calibration, maximum safe sample size and measured coating thickness are not specified in the available technical records.

## Operating principle

### Dip coating

The substrate is held by an adjustable clamp at the end of the arm. A stepper motor rotates a lead screw; the brass nut and guided carriage translate this motion into vertical displacement. The operator positions a container of coating solution on the working platform and enters the process parameters on the touchscreen.

The automatic sequence consists of homing, immersion, a dwell period, controlled withdrawal, drainage/drying and repetition for the selected number of cycles. The interface displays the active phase and allows cancellation. The adjustable arm accommodates different container positions and specimen geometries within the mechanical limits of the machine.

### Spin coating

The normal platform can be replaced with a removable container housing a brushless DC motor. An adapter attached to the motor shaft supports the substrate. After dispensing a small quantity of liquid onto the sample, the operator closes the module lid and starts the programmed cycle. Rotation distributes the liquid over the surface, while the container catches expelled liquid and facilitates cleaning.

| CAD detail: adjustable dip arm and spin container | Prototype with spin-coating container installed |
| :---: | :---: |
| <img src="images/cad-mechanism.jpg" alt="CAD detail: adjustable dip arm and spin container" width="350"> | <img src="images/prototype-spin-module.jpg" alt="Prototype with spin-coating container installed" width="350"> |

## Mechanical design

The SolidWorks assembly consists of a lower electronics compartment, an upper transparent work chamber, the vertical motion system, an adjustable sample holder and the removable spin-coating module.

<p align="center"><img src="images/cad-section.jpg" alt="Section view showing the vertical drive, adjustable arm and spin-coating module" width="580"></p>
<p align="center"><em>Section view showing the vertical drive, adjustable arm and spin-coating module</em></p>

### Enclosure and work chamber

The printed front, side and rear panels are joined to a bottom plate. Four acrylic side panels surround the upper work area; the front includes a hinged access door with a handle and latch. The top lid includes a removable ventilation plug. Rubber feet reduce transmitted vibration, and a side fan ventilates the electronics compartment. Upper and lower 12 V LED strips provide illumination.

| Front elevation | Right-side elevation |
| :---: | :---: |
| <img src="images/cad-front.jpg" alt="Front elevation" width="350"> | <img src="images/cad-right.jpg" alt="Right-side elevation" width="350"> |
| Left-side elevation | Bottom view |
| :---: | :---: |
| <img src="images/cad-left.jpg" alt="Left-side elevation" width="350"> | <img src="images/cad-bottom.jpg" alt="Bottom view" width="350"> |

### Linear motion and sample holder

The NEMA 17 motor drives the T8 lead screw through a flexible coupling. An upper ball bearing supports the opposite end of the screw to limit lateral movement. Two 8 mm guide rods and linear bearings constrain the carriage. A brass lead-screw nut is fixed to the carriage, which carries a horizontal steel rod supporting an adjustable arm. A second rod allows adjustment of the vertical clamp position. Printed PETG knobs and pressure pieces lock the adjustments. The sample clamp itself is printed in PLA+.

### Main mechanical components

| Qty. | Component | Function |
| --- | --- | --- |
| 1 set | Printed enclosure panels, base and lid | Structural housing |
| 4 | Acrylic side panels | Transparent work chamber |
| 2 | Door hinges | Access to chamber |
| 4 | Rubber feet | Vibration isolation |
| 2 | Printed guide support blocks | Support vertical guide assembly |
| 2 | 8 mm steel guide rods | Vertical guidance |
| 1 | T8 lead screw and brass nut | Rotary-to-linear motion |
| 1 | Upper ball bearing | Lead screw support |
| 4 | 8 mm linear ball bearings (two pairs listed) | Guided carriage and adjustable holder |
| 2 | 8 mm steel rods | Horizontal and vertical arm adjustment |
| 2 | PETG adjustment knobs and pressure pieces (each) | Lock adjustable arm |
| 1 | Printed carriage and clamp assembly | Hold and move specimen |
| 1 | NEMA 17 stepper motor, 42 mm | Vertical drive |
| 1 | Flexible shaft coupling | Connect motor to lead screw |
| 1 | Removable PLA+ platform and spacers | Support coating bath |
| 1 | Spin-coating container with lid | Contain expelled liquid |
| 1 | Brushless motor and printed sample adapter | Rotate substrate |
| As required | M3 screws and knurled brass inserts | Assembly and serviceability |

<p align="center"><img src="images/mechanical-hardware.jpg" alt="Steel rods, lead screw, bearings, motor and other mechanical hardware" width="680"></p>
<p align="center"><em>Steel rods, lead screw, bearings, motor and other mechanical hardware</em></p>

## Electronics and control

The internal 12 V power supply feeds the control and actuator system, LED lighting and electronics cooling fan. A microcontroller executes the user interface and process sequence. The stepper driver converts control pulses into motor phase currents; the electronic speed controller (ESC) drives the brushless spin motor. The upper limit switch supplies the reference for homing the vertical axis.

```mermaid
flowchart TD
    AC[AC mains input] --> PS[12 V DC power supply]
    PS --> REG[Voltage regulation]
    REG --> MCU[Arduino controller]
    TFT[Touchscreen TFT] <--> MCU
    LIM[Upper limit switch] --> MCU
    MCU --> STEP[Stepper driver]
    PS --> STEP
    STEP --> MOTOR[NEMA 17 motor]
    MCU --> ESC[Brushless ESC]
    PS --> ESC
    ESC --> BLDC[Spin motor]
    PS --> LED[LED lighting]
    PS --> FAN[Electronics cooling fan]
```

*Functional block diagram of the documented system. It is not a pin-level wiring schematic.*

### Original electrical design

<p align="center"><img src="images/electrical-sketch.jpg" alt="Original hand-drawn electronics concept, dated December 5, 2024" width="700"></p>
<p align="center"><em>Original hand-drawn electronics concept, dated December 5, 2024</em></p>

The early circuit sketch identifies a 12 V / 5 A source, ATmega328P, a 16 MHz oscillator, voltage regulators, MOSFET switching for auxiliary loads, an A4988-type stepper driver, TFT display and brushless ESC. It is retained here as a development record rather than a verified final wiring diagram. The 2025 final parts list specifies an Arduino Mega, a 4.5-inch TFT and a 20 A ESC; earlier sketches show a 2.8-inch display and 30 A ESC. The driver is labeled A4998 in the parts list and A4988 in the drawing. The precise installed part numbers and wiring should be checked against the physical prototype and original firmware before reproduction.

### Main electrical components

| Qty. | Component | Role |
| --- | --- | --- |
| 1 | 12 V / 5 A DC supply | Main power |
| 1 | Arduino Mega (final parts list) | Control and user interface |
| 1 | TFT touchscreen (4.5 in in final parts list) | Parameter entry and status |
| 1 | A4988-type stepper driver (verify markings) | Stepper motor control |
| 1 | 20 A ESC (final parts list) | BLDC motor control |
| 1 | Normally open limit switch, 5 V | Upper-axis homing reference |
| 1 | Step-down module, listed as 300 W | Voltage conversion |
| 2 | 12 V LED strips | Internal and lower lighting |
| 1 | Cooling fan | Electronics ventilation |
| 1 | Switched power inlet and cable | AC input |
| As required | JST connectors, jumpers, AWG 22 wire | Interconnections |

| Preliminary electronics testing | Controller and wiring during integration |
| :---: | :---: |
| <img src="images/electronics-test.jpg" alt="Preliminary electronics testing" width="350"> | <img src="images/wiring-test.jpg" alt="Controller and wiring during integration" width="350"> |

## Firmware and user interface

The control software was developed using the Arduino environment (Arduino C/C++). The original menu diagram identifies three main modes: **AUTO**, **MANUAL** and **HOME**. AUTO performs homing before the user selects a process. HOME seeks the upper endstop to establish a known position. MANUAL provides direct control of the dip axis or spin motor.

| Dip coating parameters | Spin coating parameters |
| --- | --- |
| Travel distance | Rotational speed |
| Immersion speed | Spin duration |
| Immersion dwell time | Number of cycles |
| Withdrawal speed | |
| Drainage time and number of cycles | |

During the automatic process, the display reports the current phase and time, and provides a cancel control. In manual mode, the flowchart shows up/down movement and speed adjustment for the linear axis, and PWM adjustment for the spin motor. The documented manual ranges are menu-design values, not independently verified actuator limits. The linear motion conversion was calibrated during development.

<p align="center"><img src="images/control-flowchart.png" alt="Original touchscreen menu and program flowchart (Spanish labels)" width="850"></p>
<p align="center"><em>Original touchscreen menu and program flowchart (Spanish labels)</em></p>
| Touchscreen during initial firmware testing | Arduino firmware development screenshot |
| :---: | :---: |
| <img src="images/touchscreen-test.jpg" alt="Touchscreen during initial firmware testing" width="350"> | <img src="images/firmware-test.png" alt="Arduino firmware development screenshot" width="350"> |

The original executable source files are not included in this documentation package. The flowchart and development photographs record the design, but do not replace the firmware needed to reproduce the interface and timing logic.

## Manufacturing and assembly

### 3D printing

The structural components were printed using **eSUN PLA+ on Elegoo Neptune 4 FDM printers**. PETG was specified for the adjustment knobs and pressure pieces. The CAD design was developed around measured hardware dimensions, with tolerances added for fixed and sliding components. M3 brass inserts provide reusable threaded connections in the printed parts.

Layer height, nozzle diameter, infill, wall count, printing temperature and individual part print orientation were not recorded in the available documentation. They should be selected after reviewing the original CAD geometry, expected loads and material compatibility rather than treated as validated print settings.

| Fabrication on an FDM printer | Printed structural panels and mechanism components |
| :---: | :---: |
| <img src="images/printing-process.jpg" alt="Fabrication on an FDM printer" width="350"> | <img src="images/printed-parts.jpg" alt="Printed structural panels and mechanism components" width="350"> |

### Assembly overview

1. Print the structural and mechanical parts; prepare acrylic panels, threaded inserts and fasteners.
2. Assemble the lower enclosure and mount the power supply, controller, motor drivers, cooling fan and touchscreen.
3. Install the guide rods, carriage, lead screw, support bearing, stepper motor and coupling. Check that the assembly moves freely through its travel.
4. Fit the adjustable arm, substrate clamp and removable working platform. Assemble the spin-coating container, brushless motor and sample adapter separately.
5. Install the acrylic chamber, front door, top lid and lighting. Route and secure the wiring, then configure and test homing and actuator control before coating any samples.

This sequence is an assembly overview inferred from the documented design and construction photographs, not an original step-by-step service manual.

| Assembly before final finishing | Spin module and touchscreen installed |
| :---: | :---: |
| <img src="images/prototype-open.png" alt="Assembly before final finishing" width="350"> | <img src="images/prototype-spin-module.jpg" alt="Spin module and touchscreen installed" width="350"> |

### Safety and operating limitations

This is a research prototype, not a certified laboratory instrument. Verify electrical isolation, protective earthing where applicable, overcurrent protection, enclosure integrity and a safe means of stopping the actuators. Keep hands clear of moving parts and operate the spin module only with a securely retained, balanced sample and its lid in place. The acrylic enclosure and passive vent are not a fume hood, and neither PLA+ nor acrylic is compatible with every coating solvent. Evaluate chemical compatibility, ventilation and fire hazards before use. The documented design does not establish certified containment or interlock performance.

## Development and testing

Development began on November 29, 2024, as a low-cost dip-coating instrument for materials research. The design expanded to include a removable spin module. The development sequence involved reviewing existing machines and research, sketching mechanisms, selecting actuators and electronics, programming the touchscreen, calibrating the linear axis, modeling the enclosure in SolidWorks, printing parts, wiring and integrating the prototype.

| Early concept sketches | Preliminary mechanical layout |
| :---: | :---: |
| <img src="images/concept-sketch.jpg" alt="Early concept sketches" width="350"> | <img src="images/mechanical-sketch.jpg" alt="Preliminary mechanical layout" width="350"> |

The May 2025 report records a functional prototype with the intended touchscreen control, dip and spin motion, and lighting. Its reported component expenditure was approximately MXN 5,000, compared with an initial estimate of MXN 3,513. It does not include a quantified comparison of film thickness, uniformity, repeatability, load capacity or long-term durability.

<p align="center"><img src="images/original-budget.jpg" alt="Original preliminary component budget (MXN; historical estimates)" width="800"></p>
<p align="center"><em>Original preliminary component budget (MXN; historical estimates)</em></p>

## Technical drawings

The following original drawings were prepared during the patent-documentation process. They record the machine geometry, exterior arrangement and internal mechanism; they do not establish that a patent was granted.

| Annotated isometric drawing | Sectioned right-side drawing |
| :---: | :---: |
| <img src="images/patent-isometric-annotated.png" alt="Annotated isometric drawing" width="350"> | <img src="images/patent-section.png" alt="Sectioned right-side drawing" width="350"> |
| Isometric view | Right-side view |
| :---: | :---: |
| <img src="images/patent-isometric.png" alt="Isometric view" width="350"> | <img src="images/patent-right.png" alt="Right-side view" width="350"> |
| Left-side view | Rear view |
| :---: | :---: |
| <img src="images/patent-left.png" alt="Left-side view" width="350"> | <img src="images/patent-rear.png" alt="Rear view" width="350"> |
<p align="center"><img src="images/patent-bottom.png" alt="Bottom view" width="350"></p>
<p align="center"><em>Bottom view</em></p>

The numbered isometric drawing identifies the enclosure panels, acrylic chamber, door, top lid, ventilation plug, touchscreen and feet. The sectioned view illustrates the control compartment, stepper drive, lead screw, bearing support, adjustable arm, working platform, removable spin module and lighting.

## Project status and future improvements

The prototype was documented in 2025 and subsequently presented in a 2026 innovation proposal. This repository documentation records the design and development process. Further work could focus on publishing the editable CAD and firmware, producing a verified wiring schematic and full bill of materials, calibrating linear speed and RPM, measuring coating uniformity, improving liquid containment and chemical compatibility, and validating electrical and mechanical safeguards.

### Documentation package

```text
README.md
images/       Original prototype photographs, CAD views,
              development sketches and technical drawings
```

Native SolidWorks files, printable STL/STEP exports and Arduino source code are not included in this package. They may be added separately once available and authorized for distribution.

## References and credits

### Project records

- *Automatic Dip Coating Machine — Initial Proposal and Development Log*, started November 29, 2024.
- *Máquina de Recubrimiento por Inmersión y Giro*, Emprendedores Ingeniosos project report, May 13, 2025.
- *Máquina de Recubrimiento por Inmersión y Giro*, Premio a la Innovación Mexicana proposal, May 23, 2026.
- Patent drafting materials, original technical figures and technology search matrix prepared during project development.

### Background reading

- Dunlap, C. and Featherstone, S. [Design and fabrication of a low-cost and programmable dip coating machine](https://www.sciencedirect.com/science/article/pii/S2468067222001092).
- Loza M., D., Guerrero, V. H. and Dabirian, R. [Spin Coater y Dip Coating Machine](https://revistas.unal.edu.co/index.php/momento/article/view/50622/63635).
- Ospina-Calderón, J. A., Lota-Mendoza, C. A. and Betin-Bohórquez. [Design and construction of a dip coater for SiO₂ coatings by the sol-gel technique](https://journal.universidadean.edu.co/index.php/Revistao/article/view/2577/2067).
- University of Texas at Dallas. [Spin coat theory](https://cores.research.utdallas.edu/manuals/spin-coat-theory/).
- [Dip coating — Dassault Systèmes](https://www.3ds.com/make/guide/finishing/dip-coating).

Selected prior-art publications reviewed during the technology search include [CN207899680U](https://patents.google.com/patent/CN207899680U/en), [CN209597545U](https://patents.google.com/patent/CN209597545U/en), [US2002037366A1](https://patents.google.com/patent/US2002037366A1/en) and [CN219377765U](https://patents.google.com/patent/CN219377765U/en). These references document the design research and do not constitute a freedom-to-operate or novelty opinion.

## Authorship and licensing

**Project developer:** Irving Alejandro Pérez Roque.  
**Institutional context:** FIME, Universidad Autónoma de Nuevo León, Mexico.  
**Co-inventor identified in the invention documentation:** M.C. José Alfredo Godinez Yerena.

The project was developed in an institutional research context. Publication and licensing of the underlying design, software and documentation are subject to confirmation of the relevant rights and permissions. A public repository does not by itself confer patent rights or an open-source license. Any applicable license must be established by the authorized rights holders.
