# 💧 Central ODS 6 — Sistema de Monitoreo de Calidad del Agua

![C++17](https://img.shields.io/badge/C%2B%2B-17%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![POO](https://img.shields.io/badge/Paradigma-POO-10B981?style=for-the-badge)
![SCRUM](https://img.shields.io/badge/Metodolog%C3%ADa-SCRUM-3B82F6?style=for-the-badge)
![ODS 6](https://img.shields.io/badge/ODS_6-Agua_Limpia_y_Saneamiento-0EA5E9?style=for-the-badge)
![Versión](https://img.shields.io/badge/Versi%C3%B3n-v3.0--final-F59E0B?style=for-the-badge)

Sistema desarrollado en **C++** bajo el paradigma de **Programación Orientada a Objetos (POO)** y metodología **SCRUM** para simular una red dinámica de sensores de calidad del agua (pH y temperatura), alineado al **ODS 6 (Agua limpia y saneamiento)**.

Incluye validación segura de entradas en consola, doble manejo de excepciones personalizadas, registro histórico en `.txt` con marca de tiempo y generación automática de un **Dashboard Web estilo SCADA** en HTML5 con auto-actualización en vivo.

---

## 🎯 Problema y Alineación con ODS 6

El deterioro en la calidad de los cuerpos de agua dulce requiere una detección oportuna de anomalías fisicoquímicas antes de que afecten ecosistemas o comunidades. Este proyecto contribuye directamente al **ODS 6**:
- **Meta 6.1:** Lograr acceso universal y equitativo a agua potable segura.
- **Meta 6.3:** Reducir la contaminación y mitigar riesgos hídricos mediante monitoreo continuo y alertas tempranas.

---

## ✨ Características Principales (Fase 3 / Sprint 3)

- **Escalabilidad dinámica:** Administración de sensores mediante `std::vector<SensorGlobal*>` sin límite fijo de nodos.
- **Arquitectura POO completa:** Clase abstracta `SensorGlobal`, interfaces múltiples (`Lectura`, `Alerta`, `Reportable`), polimorfismo en tiempo de ejecución y destructores virtuales (`virtual ~SensorGlobal()`).
- **Doble manejo de excepciones:**
  - `AlertaAguaException`: Alertas por calidad del agua (pH ácido/alcalino o temperatura alta).
  - `SensorMalfunctioningException`: Fallas físicas de hardware (lecturas imposibles fuera de escala).
- **Entradas blindadas:** Funciones `leerEnteroSeguro()` y `leerFlotanteSeguro()` que eliminan bucles infinitos en consola y convierten automáticamente comas (`,`) a puntos (`.`).
- **Bitácora persistente:** Guardado automático de alertas y fallas con fecha y hora real (`localtime_s`) en `bitacora_alertas.txt`.
- **Dashboard SCADA en vivo:** Generación y sincronización automática de `dashboard.html` (auto-recarga cada **3 segundos**) con semáforo de tres niveles (*Óptimo*, *Alerta Hídrica*, *Falla Hardware*), barras de nivel y matriz consolidada.

---

## 🛠️ Tecnologías, Requisitos y Dependencias

- **Lenguaje:** C++17 o superior.
- **Dependencias externas:** **Ninguna.** Utiliza únicamente la biblioteca estándar de C++ (`<iostream>`, `<string>`, `<vector>`, `<fstream>`, `<cstdlib>`, `<ctime>`, `<iomanip>`, `<sstream>`, `<algorithm>`).
- **Entorno recomendado:** Windows 10/11 con **Visual Studio Community 2022** (o VS Code con compilador compatible).
- **Navegador web:** Chrome, Edge, Opera o Firefox (para visualizar `dashboard.html`).
- **Control de versiones:** Git y GitHub.

---

## 📂 Estructura del Repositorio

```text
Monitoreo-Agua-POO/
├── Monitoreo-Agua-POO/       # Carpeta del proyecto (código fuente final .cpp)
├── .gitattributes
├── .gitignore
├── Monitoreo-Agua-POO.slnx   # Solución de Visual Studio
└── README.md                 # Documentación principal del proyecto
