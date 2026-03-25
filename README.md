# ⚔️ Epic Combat System – Unreal Engine (C++)

A modular and extensible **combat system built in Unreal Engine using C++**, designed to support responsive melee combat, combo chaining, and animation-driven gameplay.

This system was developed with a focus on **clean architecture, scalability, and designer-friendly workflows**, enabling rapid iteration and high-quality combat feel.

---

## 🎮 Overview

The **Epic Combat System** is a gameplay framework that handles:

- Combo-based melee combat  
- Animation-driven attacks  
- Input buffering and timing windows  
- Damage handling and hit detection  
- Modular and reusable combat logic  

The system is designed to be **data-driven and easily extendable**, making it suitable for action RPG or combat-heavy games.

---

## ⚙️ Core Architecture

The combat system is built using a **modular C++ architecture integrated with Unreal Engine systems**.

### 🔹 Key Design Principles
- Separation of gameplay logic and animation  
- Modular system design for flexibility  
- Data-driven approach for easy tuning  
- Tight integration with Unreal’s Animation System  

---

## 💥 Combat System Features

### 🔫 Combo System
- Supports **multi-stage combo chains**  
- Each attack can transition into the next based on:
  - Input timing  
  - Animation state  
- Designed using **combo windows and state transitions**

### ⏱️ Input Buffering
- Stores player input during animations  
- Executes the next attack when the combo window opens  
- Ensures responsive and fluid combat experience  

### 🎯 Attack Timing Windows
- Each attack has defined:
  - Start window  
  - Combo window  
  - Recovery window  
- Enables precise control over combat flow  

---

## 🎥 Animation-Driven Combat

The system relies heavily on **Animation Montages**:

- Attacks are triggered via animation montages  
- Uses **Anim Notifies** to:
  - Activate hit detection  
  - Enable combo transitions  
  - Trigger effects  

### Benefits:
- Synchronizes gameplay with animation  
- Provides better visual feedback  
- Allows designers to tweak timing without code changes  

---

## 🧠 Hit Detection & Damage System

### 🔹 Hit Detection
- Implemented using collision traces / hitboxes  
- Triggered during animation notify windows  
- Ensures accurate hit timing  

### 🔹 Damage System
- Applies damage to targets upon successful hit  
- Supports:
  - Multiple targets  
  - Hit validation  
  - Damage scaling (can be extended)  

---

## 🔄 State Management

- Combat flow controlled using **state-based logic**:
  - Idle  
  - Attacking  
  - Combo chaining  
  - Recovery  

- Prevents invalid transitions and ensures stable gameplay  

---

## 🧩 Extensibility

The system is designed to be easily extendable:

- Add new attacks without modifying core logic  
- Modify combo chains through data/config  
- Extend to support:
  - Ranged combat  
  - Abilities / skills  
  - Enemy AI combat  

---

## 🛠️ Tools & Technologies

- **Engine:** Unreal Engine  
- **Language:** C++  
- **Animation System:** Animation Montages + Anim Notifies  

---

## 💡 Key Learnings

- Importance of **animation-driven gameplay systems**  
- Designing **responsive combat with input buffering**  
- Managing **state transitions and timing windows**  
- Building systems that are both **programmable and designer-friendly**  

---

## 📌 Future Improvements

- Hit reaction system (stagger, knockback)  
- Enemy combat integration  
- Advanced combo branching system  
- Ability and skill system integration  
- Network replication (multiplayer support)  

---

## 👨‍💻 Author

**Gopi Velmurugan**  
- LinkedIn: https://www.linkedin.com/in/gopi-velmurugan-65249716a/  
- Email: gopiofficialca20@gmail.com  

---

## ⭐ Notes

This system demonstrates my experience in **gameplay programming using Unreal Engine C++**, focusing on building **responsive, scalable, and animation-driven combat systems**.
