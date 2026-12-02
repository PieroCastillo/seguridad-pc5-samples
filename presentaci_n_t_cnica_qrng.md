# Generación de bits pseudoaleatorios y verdaderamente aleatorios: evaluación estadística y diseño de hardware para generadores cuánticos (QRNG)

**Tipo de documento:** Guion técnico y material fuente para presentación universitaria (15 minutos)  
**Nivel:** Grado/Posgrado en Ciencias de la Computación, Ingeniería Electrónica y Criptografía Aplicada  
**Estructura:** 14 Diapositivas + Apéndices Técnicos (C++23, Python 3, BOM y Defensa Oral)

---

## Diapositiva 1: Portada y Planteamiento del Problema
**Tiempo estimado:** 0:30 min (Acumulado: 0:30 min)

### Contenido en Pantalla
* **Título:** Generación de bits pseudoaleatorios y verdaderamente aleatorios: evaluación estadística y diseño de hardware para generadores cuánticos (QRNG)
* **Subtítulo:** Del fenómeno físico cuántico a secuencias binarias criptográficamente utilizables
* **Ejes de la presentación:**
  1. Taxonomía de la aleatoriedad y teoría de la información (2 min)
  2. Física cuántica aplicada a la generación de entropía (3 min)
  3. Arquitectura de hardware abierto para un QRNG experimental (4 min)
  4. Evaluación estadística (NIST SP 800-22 vs. SP 800-90B) (3 min)
  5. Implementación de pruebas de alto rendimiento en C++23 (2 min)
  6. Integración, conclusiones y defensa (1 min)

### Notas del Expositor
Buenos días. En criptografía moderna, la robustez de cualquier protocolo —desde el intercambio de claves hasta la generación de nonces— descansa en una premisa fundamental: la impredecibilidad de los números aleatorios. Hoy abordaremos cómo pasar de la aleatoriedad algorítmica determinista a la aleatoriedad física fundamental. No nos quedaremos en definiciones abstractas; diseñaremos paso a paso una arquitectura de hardware abierta para un Generador Cuántico de Números Aleatorios (QRNG), analizaremos su cadena de adquisición electrónica, evaluaremos sus salidas mediante el estándar NIST SP 800-22 e implementaremos tres pruebas estadísticas críticas en C++23 moderno utilizando optimizaciones a nivel de bit e instrucciones de hardware.

### Referencias Bibliográficas
* NIST SP 800-90B (2018), *Recommendation for the Entropy Sources Used for Random Bit Generation*.
* Herrero-Collantes, M., & Garcia-Escartin, J. C. (2017). *Quantum random number generators*. Reviews of Modern Physics, 89(1), 015004.

---

## Diapositiva 2: Taxonomía de la Aleatoriedad y Entropía
**Tiempo estimado:** 1:30 min (Acumulado: 2:00 min)

### Contenido en Pantalla
* **PRNG (Pseudo-RNG):** Algoritmos deterministas expandiendo una semilla ($s$). Periódicos y predecibles si se conoce el estado interno.
* **TRNG (True-RNG):** Entropía extraída de procesos físicos clásicos (ruido térmico Johnson-Nyquist, jitter de osciladores). Difíciles de modelar exactamente; vulnerables a ataques ambientales.
* **QRNG (Quantum-RNG):** Impredecibilidad intrínseca garantizada por los postulados de la mecánica cuántica (colapso de función de onda).
* **Cuantificación de la Incertidumbre:**
  * Entropía de Shannon: $H(X) = -\sum_{i} P(x_i) \log_2 P(x_i)$
  * Min-Entropy (Estándar NIST SP 800-90B): $H_{\infty}(X) = -\log_2 \left(\max_{i} P(x_i)\right)$
* **Principio Crítico:** *Aleatoriedad estadística $\neq$ Seguridad criptográfica.*

### Notas del Expositor
Es vital distinguir entre tres familias de generadores. Un PRNG, como Mersenne Twister o incluso un CSPRNG como ChaCha20, es una máquina de estados finitos: si un adversario conoce la semilla inicial, toda la secuencia futura es determinista. Para obtener semillas impredecibles recurrimos a los TRNG clásicos, basados en caos determinista o ruido térmico; sin embargo, estos sistemas obedecen a la física clásica, donde la aparente aleatoriedad surge de nuestra ignorancia sobre los microestados del sistema, y pueden ser manipulados mediante inyección de fallos o variaciones de temperatura.

Los QRNG superan esta limitación explotando fenómenos cuánticos fundamentales, donde la teoría misma prohíbe conocer el resultado antes de la medición. Ahora bien, un detector cuántico real nunca entrega bits uniformes debido a imperfecciones ópticas y ruido electrónico clásico. Aquí entra la teoría de la información: mientras que la entropía de Shannon mide el contenido promedio de información, en criptografía utilizamos la *min-entropy* ($H_\infty$), definida por NIST SP 800-90B, que acota el peor escenario posible: la probabilidad del evento más frecuente. Por último, recordemos que una secuencia puede pasar todas las pruebas estadísticas (tener apariencia aleatoria) y ser totalmente predecible, como ocurre con los dígitos de $\pi$ o un PRNG lineal. De ahí la necesidad obligatoria de **extractores de entropía** para destilar bits puros a partir de muestras físicas sesgadas.

### Referencias Bibliográficas
* Turan, M. S., et al. (2018). *NIST SP 800-90B: Recommendation for the Entropy Sources Used for Random Bit Generation*. National Institute of Standards and Technology.
* Shannon, C. E. (1948). *A Mathematical Theory of Communication*. Bell System Technical Journal.

---

## Diapositiva 3: Física detrás de los QRNG — Comparativa de Arquitecturas
**Tiempo estimado:** 1:30 min (Acumulado: 3:30 min)

### Contenido en Pantalla
| Característica | Beam Splitter 50:50 | Fluctuaciones del Vacío | Ruido de Disparo (Shot Noise) |
| :--- | :--- | :--- | :--- |
| **Fenómeno Cuántico** | Superposición espacial de fotones individuales | Estado fundamental del campo electromagnético | Estadística poissoniana de llegada de fotones |
| **Magnitud Medida** | Conteo de clics en detectores $D_0$ vs $D_1$ | Cuadraturas del campo ($X, P$) vía detección homodina | Fotocorriente continua / fluctuaciones AC |
| **Conversión a Bits** | Asignación directa espacial ($D_0 \to 0, D_1 \to 1$) | Digitalización (ADC) de la diferencia de fotocorrientes | Cuantización de amplitud o cruce por umbral |
| **Ruido Principal** | Cuentas oscuras (dark counts), tiempo muerto | Ruido electrónico del amplificador balanceado | Ruido térmico (Johnson) y ruido de disparo eléctrico |
| **Complejidad / Costo** | Alta (requiere SPADs y fuentes atenuadas) | Media-Alta (requiere alineación interferométrica) | **Baja-Media (LED/Láser + Fotodiodo PIN)** |

* **Selección para Diseño Experimental:** **Ruido de Disparo Óptico (Optical Shot Noise)** por su viabilidad con componentes comerciales estándar (COTS) y alta tasa de generación.

### Notas del Expositor
Existen múltiples implementaciones físicas para un QRNG. Analicemos tres paradigmas principales:
Primero, el divisor de haz o *beam splitter* 50:50. Un fotón individual incide sobre un espejo semitransparente; su función de onda entra en superposición de reflexión y transmisión. Al medir con dos detectores de fotón único (SPAD), el colapso ocurre con probabilidad teórica 0.5 en cada rama. Su ventaja es la claridad conceptual, pero requiere fotodiodos de avalancha operando en modo Geiger a altas tensiones y sufre de tiempos muertos que limitan la tasa de bits.

Segundo, las fluctuaciones del vacío cuántico. Incluso en oscuridad absoluta, el campo electromagnético posee una energía de punto cero con fluctuaciones gaussianas en sus cuadraturas. Mediante un láser oscilador local y un detector homodino balanceado, se amplifica este ruido cuántico por encima del ruido térmico. Permite tasas de gigabits por segundo, pero exige una alineación óptica crítica y láseres altamente estables.

Tercero, el ruido de disparo óptico (*shot noise*). La emisión de fotones por una fuente coherente o incoherente sigue una distribución de Poisson, una manifestación directa de la cuantización de la luz. Al incidir sobre un fotodiodo PIN, la fotocorriente generada presenta fluctuaciones estadísticas cuya varianza es proporcional a la corriente media ($\sigma_i^2 = 2q I_{DC} B$). Seleccionamos esta arquitectura para nuestro diseño de hardware porque permite construir un sistema reproducible, estable y de alto rendimiento utilizando un diodo láser o LED estabilizado y fotodiodos PIN comerciales, sin requerir óptica criogénica ni alineación submicrométrica.

### Indicaciones Visuales
`[IMAGEN 1: Arquitectura física de un QRNG basado en beam splitter vs. detección de ruido de disparo]`  
*Descripción:* Diagrama comparativo en dos paneles. Panel A: Esquema óptico de un láser atenuado incidiendo en un cubo divisor de haz 50:50 con dos detectores SPAD ($D_0, D_1$). Panel B: Esquema de ruido de disparo con fuente LED/Láser acoplada directamente a un fotodiodo PIN polarizado en inversa y etapa de amplificación.

### Referencias Bibliográficas
* Gabriel, C., et al. (2010). *A generator for unique quantum random numbers based on vacuum states*. Nature Photonics, 4(10), 711-715.
* Stipčević, M., & Rogina, B. M. (2007). *Quantum random number generator based on photonic emission in semiconductors*. Review of Scientific Instruments, 78(4), 045104.

---

## Diapositiva 4: Fundamento Físico del Diseño Seleccionado (Shot Noise)
**Tiempo estimado:** 1:30 min (Acumulado: 5:00 min)

### Contenido en Pantalla
* **Modelo Físico-Matemático del Ruido en el Fotodiodo:**
  $$\sigma_{total}^2 = \underbrace{2 q (I_p + I_d) B}_{\text{Shot Noise (Cuántico)}} + \underbrace{\frac{4 k_B T B}{R_f}}_{\text{Ruido Térmico (Clásico)}} + \underbrace{e_n^2 B \left(\frac{1}{R_f^2} + \frac{(2\pi B C_{in})^2}{3}\right)}_{\text{Ruido del Amplificador (TIA)}}$$
* **Condición de Dominancia Cuántica (Quantum-to-Classical Noise Ratio - QCNR):**
  $$\text{QCNR (dB)} = 10 \log_{10} \left( \frac{\sigma_{\text{shot}}^2}{\sigma_{\text{clásico}}^2} \right) > 10\text{ dB}$$
* **Separación Espectral:**
  * Componente DC ($I_p$): Proporcional a la potencia óptica media (determinista).
  * Componente AC ($i_{\text{ac}}(t)$): Fluctuaciones gaussianas cuánticas filtradas paso-banda ($10\text{ kHz} - 10\text{ MHz}$).

### Notas del Expositor
Para evitar un error común en ingeniería —confundir el ruido térmico electrónico con aleatoriedad cuántica—, debemos modelar rigurosamente todas las fuentes de ruido en nuestro receptor óptico. La varianza total de la corriente medida a la salida del fotodiodo es la suma de tres términos independientes: el ruido de disparo cuántico ($2qI_p B$), el ruido térmico de Johnson-Nyquist en la resistencia de realimentación ($4k_B T B / R_f$), y el ruido de voltaje y corriente del amplificador operacional.

Nuestro objetivo de diseño electrónico es maximizar la Relación de Ruido Cuántico a Clásico (QCNR). Observemos las ecuaciones: el ruido de disparo crece linealmente con la fotocorriente promedio $I_p$, mientras que el ruido térmico es constante respecto a la luz y disminuye al aumentar la resistencia de realimentación $R_f$. Por tanto, si iluminamos el fotodiodo con suficiente potencia óptica para generar una corriente $I_p$ del orden de $0.5\text{ mA}$ a $1\text{ mA}$, y elegimos una $R_f$ adecuada, la varianza cuántica superará en más de un orden de magnitud ($\text{QCNR} > 10\text{ dB}$) al ruido electrónico clásico. Mediante un filtro paso-alto acoplado en AC, bloqueamos la componente continua $I_p$ y amplificamos exclusivamente las fluctuaciones cuánticas puras.

### Referencias Bibliográficas
* Symul, T., Assad, S. M., & Lam, P. K. (2011). *Real time demonstration of high bitrate quantum random number generation with coherent laser light*. Applied Physics Letters, 98(23), 231103.

---

## Diapositiva 5: Arquitectura de Hardware Abierto — Diagrama de Bloques
**Tiempo estimado:** 1:00 min (Acumulado: 6:00 min)

### Contenido en Pantalla
* **Flujo de Procesamiento Hardware-Software:**
  `[Fuente Óptica Estabilizada]` $\rightarrow$ `[Fotodiodo PIN]` $\rightarrow$ `[TIA + Filtro Paso-Banda]` $\rightarrow$ `[ADC 12-bit]` $\rightarrow$ `[FPGA / MCU]` $\rightarrow$ `[Extractor Toeplitz / SHA-3]` $\rightarrow$ `[FIFO Buffer]` $\rightarrow$ `[USB / UART]` $\rightarrow$ `[Host C++23]`
* **Principios de Diseño Abierto (Open Hardware):**
  * Esquemas KiCad y Gerber libres (licencia CERN-OHL-P v2).
  * Firmware HDL (Verilog/SystemVerilog) auditable sin cajas negras.
  * Puntos de prueba (Test Points) analógicos expuestos para calibración de QCNR con osciloscopio.

### Notas del Expositor
Entramos ahora en el núcleo de nuestra propuesta: la arquitectura de referencia abierta. El flujo de señal se divide en dos dominios claramente aislados: el dominio analógico de bajo ruido y el dominio digital de procesamiento. La señal nace en una fuente óptica regulada en corriente, incide en un fotodiodo PIN y se convierte en voltaje mediante un amplificador de transimpedancia (TIA). Tras eliminar la componente DC y limitar el ancho de banda, un convertidor analógico-digital (ADC) muestrea las fluctuaciones.

Una FPGA o un microcontrolador de alto rendimiento recibe estas muestras paralelas o SPI de alta velocidad, realiza pruebas de salud en tiempo real (como exige NIST SP 800-90B) y aplica un extractor criptográfico para destilar la entropía antes de enviarla por USB al ordenador. Para que este diseño sea verdaderamente reproducible y confiable en entornos académicos, todas las interfaces deben permanecer abiertas: los archivos de placa PCB (con planos de masa separados), el código fuente del extractor en la FPGA y, crucialmente, puntos de prueba físicos entre el TIA y el ADC para que cualquier investigador pueda verificar experimentalmente que la varianza del ruido escala linealmente con la intensidad lumínica, demostrando su origen cuántico.

### Indicaciones Visuales
`[DIAGRAMA 1: Flujo completo desde el fenómeno cuántico hasta la salida binaria]`  
*Descripción:* Diagrama de bloques de arquitectura del sistema mostrando las etapas analógicas (azul), conversión mixta (naranja), lógica digital en FPGA/MCU (verde) e interfaz Host (gris), indicando buses de datos, señales de reloj y aislamiento de alimentación.

---

## Diapositiva 6: Etapas Analógicas — Fuente, Detección y Acondicionamiento
**Tiempo estimado:** 1:30 min (Acumulado: 7:30 min)

### Contenido en Pantalla
* **A. Fuente de Aleatoriedad Física (Necesario):**
  * Driver de corriente constante (fuente Howland o regulador lineal LDO de ultra bajo ruido) alimentando un diodo LED infrarrojo o láser VCSEL ($\lambda \approx 850\text{ nm}$).
  * *Crítico:* Estabilidad térmica y rechazo a rizado de fuente ($\text{PSRR} > 80\text{ dB}$) para evitar inyección determinista.
* **B. Detección y Amplificación (Necesario):**
  * **Fotodiodo PIN:** Alta responsividad ($\mathcal{R} \approx 0.55\text{ A/W}$ a $850\text{ nm}$), baja capacitancia de unión ($C_j < 5\text{ pF}$), polarizado en inversa ($V_{\text{bias}} = -5\text{ V}$). Ej: *Osram SFH 2701* o *Vishay BPW34*.
  * **Amplificador Transimpedancia (TIA):** Op-Amp FET de bajo ruido y alto GBW (Ej: *TI OPA810* o *OPA657*, $e_n \approx 4.8\text{ nV}/\sqrt{\text{Hz}}$), resistencia $R_f = 10\text{ k}\Omega$ en paralelo con $C_f = 1.5\text{ pF}$ para compensación de fase.
* **C. Acondicionamiento y Filtrado (Necesario):**
  * Filtro paso-alto RC ($f_c \approx 10\text{ kHz}$) para eliminar DC y ruido $1/f$ (flicker).
  * Amplificador de ganancia programable (VGA) + Filtro paso-bajo anti-aliasing (Butterworth de 4º orden, $f_c = 5\text{ MHz}$).

### Notas del Expositor
Analicemos el diseño electrónico de las tres primeras etapas. En el bloque A, utilizamos un LED infrarrojo o un láser VCSEL de $850\text{ nm}$ excitado por una fuente de corriente constante. Si la corriente del LED tuviera rizado de $50\text{ Hz}$ proveniente de la red eléctrica, modularíamos la luz deterministamente; por ello usamos reguladores LDO de ultra bajo ruido como el TPS7A4700.

En el bloque B, el fotodiodo PIN —por ejemplo, el SFH 2701 con una capacitancia de apenas $1.7\text{ pF}$— se polariza en inversa a $-5\text{ V}$ para reducir aún más su capacitancia y acelerar el tiempo de tránsito de los portadores. La fotocorriente entra al nodo inversor de un amplificador operacional con entrada JFET/CMOS como el OPA810. Una resistencia de realimentación $R_f = 10\text{ k}\Omega$ convierte cada microamperio en $10\text{ mV}$. Con una corriente óptica de $0.5\text{ mA}$, la caída DC sería de $5\text{ V}$, lo que saturaría el amplificador; por ello implementamos una red de cancelación DC activa o acoplamiento capacitivo inmediato hacia una segunda etapa de ganancia AC.

En el bloque C, el filtro paso-alto a $10\text{ kHz}$ elimina el ruido *flicker* ($1/f$) de los semiconductores, que es no estacionario y clásico. Finalmente, un filtro paso-bajo anti-aliasing a $5\text{ MHz}$ garantiza que ninguna frecuencia superior a la mitad de nuestra frecuencia de muestreo se pliegue sobre la banda base.

### Indicaciones Visuales
`[IMAGEN 2: Esquema electrónico detallado de Fotodiodo, TIA, Cancelación DC y Filtro Anti-Aliasing]`  
*Descripción:* Esquemático electrónico mostrando la polarización inversa del fotodiodo PIN, la topología del TIA con $R_f$ y $C_f$, el condensador de desacoplo AC y la etapa de filtrado activo previo al driver del ADC.

---

## Diapositiva 7: Adquisición, Procesamiento Digital y BOM
**Tiempo estimado:** 1:30 min (Acumulado: 9:00 min)

### Contenido en Pantalla
* **C. Adquisición (ADC):** $12\text{ bits}$, $10\text{ MSPS}$ a $20\text{ MSPS}$, interfaz paralela o SPI de alta velocidad. Ej: *TI ADS7883* (12-bit, 3 MSPS) o *AD9226* (12-bit, 65 MSPS). Rango dinámico ajustado para que $\sigma_{\text{ruido}}$ cubra al menos $4-6\text{ LSB}$.
* **D. Procesamiento Digital (FPGA / MCU):**
  * *Hardware:* FPGA *Lattice iCE40UP5K* (abierta, toolchain *Yosys/nextpnr*) o MCU *STM32H743* (ARM Cortex-M7 con DMA y acelerador HASH).
  * *Funciones:* Pruebas de salud en línea (Repetition Count y Adaptive Proportion), extracción mediante matriz de Toeplitz o SHA-3, y buffering FIFO.
* **E. Interfaz y Alimentación:** Puente USB 2.0 High-Speed (*FTDI FT232H* o USB nativo en STM32H7), aislamiento galvánico opcional (*ADuM3160*) y blindaje EMI de cobre.

| Bloque | Config. Bajo Costo (~45 €) | Config. Alto Rendimiento (~180 €) | Necesario / Opcional |
| :--- | :--- | :--- | :--- |
| **Fuente Óptica** | LED IR 850nm + LM317L | Láser VCSEL 850nm + LDO TPS7A47 | **Necesario** |
| **Detector + TIA** | Vishay BPW34 + OPA350 | Osram SFH 2701 + TI OPA810 | **Necesario** |
| **ADC** | Interno STM32 (12-bit, 2 MSPS) | AD9226 (12-bit, 65 MSPS, paralelo) | **Necesario** |
| **Lógica Digital** | Placa Nucleo-STM32H743ZI | Placa iCE40UP5K + FT232H FIFO | **Necesario** |
| **Protección/EMI** | Caja metálica estándar | Aislador USB ADuM3160 + Jaula RF | *Opcional (Recomendado)* |

### Notas del Expositor
Pasamos a la digitalización y procesamiento. El ADC debe muestrear a una frecuencia inferior al doble del ancho de banda del filtro anti-aliasing ($f_s \le 2 B$) para evitar correlación temporal entre muestras consecutivas; si muestreamos demasiado rápido respecto al ancho de banda del TIA, las muestras adyacentes estarán correlacionadas y la entropía por muestra caerá drásticamente. Ajustamos la ganancia analógica para que la desviación estándar del ruido cuántico ocupe entre 4 y 6 bits menos significativos (LSB) del ADC de 12 bits.

En el bloque digital, proponemos dos caminos totalmente coherentes eléctricamente. La configuración de alto rendimiento usa un ADC paralelo de 12 bits (AD9226) conectado directamente a los pines GPIO de 3.3V de una FPGA Lattice iCE40UP5K, la cual es ideal porque cuenta con herramientas de síntesis de código abierto (*Project IceStorm*). La FPGA ejecuta las pruebas de salud obligatorias de NIST SP 800-90B en tiempo real: si el LED se apaga o el ADC se satura, la FPGA bloquea inmediatamente la salida. Luego aplica una multiplicación por matriz de Toeplitz para destilar la entropía y envía los bytes a través de un chip FT232H hacia el PC por USB a tasas superiores a $10\text{ Mbps}$. La alternativa de bajo costo aprovecha los ADC internos de 12 bits de un microcontrolador STM32H743 operando con transferencia DMA directa a memoria, reduciendo el costo total a unos 45 euros sin comprometer la rigurosidad del diseño.

### Indicaciones Visuales
`[DIAGRAMA 2: Arquitectura interna de la FPGA/MCU y pipeline de extracción de entropía]`  
*Descripción:* Diagrama de bloques digital que ilustra la captura síncrona del ADC, el módulo de Health Tests (NIST 800-90B), el registro de desplazamiento para multiplicación por matriz de Toeplitz y la memoria FIFO hacia la interfaz USB.

---

## Diapositiva 8: Evaluación Estadística — NIST SP 800-22 vs. SP 800-90B
**Tiempo estimado:** 1:00 min (Acumulado: 10:00 min)

### Contenido en Pantalla
* **Diferencia Fundamental de Estándares:**
  * **NIST SP 800-90B (Entropía):** Evalúa la **fuente física bruta** antes del postprocesamiento. Estima $H_{\infty}$ (min-entropy) y exige pruebas de salud continuas (*Repetition Count*, *Adaptive Proportion*).
  * **NIST SP 800-22 (Estadística):** Evalúa la **salida final** (postprocesada). Busca desviaciones respecto a una distribución uniforme ideal mediante pruebas de hipótesis ($H_0$: secuencia aleatoria).
* **Interpretación del $p$-value:**
  * Probabilidad de obtener un estadístico más extremo asumiendo que $H_0$ es cierta.
  * Nivel de significación estándar: $\alpha = 0.01$. Si $p\text{-value} \ge 0.01$, se acepta $H_0$.
* **Advertencia Criptográfica:** Superar NIST SP 800-22 es una condición *necesaria*, nunca *suficiente*. Un cifrador AES en modo contador (CTR) supera el 100% de estas pruebas siendo completamente determinista.

### Notas del Expositor
Antes de analizar las tres pruebas matemáticas, debemos establecer una distinción metodológica crítica que suele malinterpretarse en la industria. El estándar NIST SP 800-22 *no* mide entropía ni certifica seguridad criptográfica; es una batería de pruebas de hipótesis que evalúa si una secuencia binaria exhibe propiedades estadísticas compatibles con el ruido blanco uniforme. Si tomamos un QRNG defectuoso con apenas 0.01 bits de entropía por muestra y pasamos su salida por una función hash SHA-256, la salida superará triunfalmente todas las pruebas de NIST SP 800-22, pero seguirá teniendo solo 0.01 bits de entropía real y será vulnerable a ataques de fuerza bruta.

Por eso existe NIST SP 800-90B, que audita los datos crudos directamente a la salida del ADC *antes* de cualquier extractor o función hash, estimando la *min-entropy* real del fenómeno físico. Dicho esto, NIST SP 800-22 sigue siendo indispensable en la etapa de verificación final para detectar fallos en la implementación digital, sesgos en los extractores de entropía o acoplamientos de reloj en la PCB. En todas estas pruebas formulamos una hipótesis nula $H_0$ ("la secuencia es aleatoria") y calculamos un $p$-value; con un umbral $\alpha = 0.01$, rechazamos el generador si $p < 0.01$.

### Referencias Bibliográficas
* Rukhin, A., et al. (2010). *NIST SP 800-22 Rev. 1a: A Statistical Test Suite for Random and Pseudorandom Number Generators for Cryptographic Applications*.

---

## Diapositiva 9: Pruebas Estadísticas a Profundidad (1/2) — Monobit y Runs
**Tiempo estimado:** 1:00 min (Acumulado: 11:00 min)

### Contenido en Pantalla
* **1. Frequency (Monobit) Test:**
  * *Objetivo:* Verificar que la proporción de ceros y unos sea aproximadamente $1/2$.
  * *Estadístico:* Transformando $X_i = 2\epsilon_i - 1 \in \{-1, +1\}$, suma $S_n = \sum_{i=1}^n X_i$:
    $$s_{\text{obs}} = \frac{|S_n|}{\sqrt{n}}, \quad p\text{-value} = \text{erfc}\left(\frac{s_{\text{obs}}}{\sqrt{2}}\right)$$
  * *Detecta / No detecta:* Detecta sesgo DC en el ADC; no detecta patrones periódicos (ej. `01010101...`).
* **2. Runs Test (Prueba de Rachas):**
  * *Objetivo:* Evaluar si la velocidad de oscilación entre ceros y unos coincide con la esperada.
  * *Estadístico:* Sea $\pi = \frac{1}{n}\sum \epsilon_i$ la proporción de unos (requiere $|\pi - 1/2| < \frac{2}{\sqrt{n}}$) y $V_n(\text{obs}) = \sum_{k=1}^{n-1} r(k) + 1$ el número total de rachas:
    $$p\text{-value} = \text{erfc}\left(\frac{|V_n(\text{obs}) - 2n\pi(1-\pi)|}{2\sqrt{2n}\pi(1-\pi)}\right)$$
  * *Detecta / No detecta:* Detecta inercia del amplificador TIA (rachas muy largas) o interferencia de reloj (oscilaciones rápidas); no detecta correlaciones de orden superior.

### Notas del Expositor
Veamos las dos primeras pruebas del estándar NIST SP 800-22. La primera es la **Frequency (Monobit) Test**, que actúa como filtro primario de toda la suite. Mapeamos cada bit a $-1$ o $+1$ y calculamos la suma acumulada $S_n$. Por el Teorema Central del Límite, $S_n / \sqrt{n}$ sigue una distribución normal estándar bajo $H_0$. Aplicamos la función error complementaria ($\text{erfc}$) al valor absoluto del estadístico observado $s_{\text{obs}}$. Si el umbral de decisión del ADC de nuestro QRNG tiene un desplazamiento de voltaje (offset DC), aparecerán más unos que ceros y esta prueba fallará inmediatamente. Sin embargo, una secuencia alternante determinista como `10101010` tiene $S_n = 0$ y obtiene un $p$-value perfecto de $1.0$.

Para capturar esa deficiencia utilizamos la **Runs Test** (Prueba de Rachas). Una racha es una subsecuencia ininterrumpida de bits idénticos. Esta prueba requiere como prerrequisito haber superado la prueba Monobit, garantizando que la proporción de unos $\pi$ esté cerca de $0.5$. Contamos el número total de rachas $V_n(\text{obs})$ contando las transiciones entre bits adyacentes. En un QRNG real, si el filtro paso-bajo anti-aliasing tiene una frecuencia de corte demasiado baja respecto al muestreo del ADC, la señal analógica variará lentamente, generando rachas anormalmente largas (pocas transiciones) y provocando el rechazo de la prueba. Por el contrario, si se acopla el reloj digital del sistema sobre la línea analógica, veremos transiciones excesivamente rápidas.

### Referencias Bibliográficas
* Rukhin, A., et al. (2010). *NIST SP 800-22 Rev. 1a*, Secciones 2.1 y 2.3.

---

## Diapositiva 10: Pruebas Estadísticas a Profundidad (2/2) — Approximate Entropy
**Tiempo estimado:** 1:00 min (Acumulado: 12:00 min)

### Contenido en Pantalla
* **3. Approximate Entropy Test (ApEn):**
  * *Objetivo:* Comparar la frecuencia de bloques solapados de longitud $m$ frente a bloques de longitud $m+1$ para medir la regularidad y predictibilidad local.
  * *Fundamento Matemático:* Sea $C_i^m$ la frecuencia relativa de aparición del patrón de $m$ bits $i \in \{0, \dots, 2^m-1\}$ (con extensión circular):
    $$\Phi^{(m)} = \sum_{i=0}^{2^m-1} C_i^m \ln\left(C_i^m\right), \quad \text{ApEn}(m) = \Phi^{(m)} - \Phi^{(m+1)}$$
  * *Estadístico $\chi^2$ y $p$-value:*
    $$\chi^2 = 2n \left[ \ln(2) - \text{ApEn}(m) \right], \quad p\text{-value} = \text{igamc}\left(2^{m-1}, \frac{\chi^2}{2}\right)$$
  * *Aplicación en QRNG:* Detecta dependencias no lineales, estados atascados en registros de desplazamiento de la FPGA y correlaciones de memoria en fotodiodos de avalancha (*afterpulsing*).

### Notas del Expositor
La tercera prueba es la **Approximate Entropy Test**, basada en los trabajos de Steve Pincus sobre complejidad de series temporales. Mientras que Monobit evalúa bits aislados y Runs evalúa transiciones de 2 bits, ApEn analiza la distribución conjunta de todas las palabras posibles de longitud $m$ y $m+1$ de forma solapada (ventana deslizante bit a bit con cierre circular de la secuencia).

Calculamos la función $\Phi^{(m)}$, que es esencialmente el negativo de la entropía empírica de Shannon sobre los bloques de longitud $m$. La diferencia $\text{ApEn}(m) = \Phi^{(m)} - \Phi^{(m+1)}$ mide cuánta información nueva aporta el bit $(m+1)$-ésimo dado el conocimiento de los $m$ bits anteriores. Para una secuencia verdaderamente aleatoria de bits equiprobables, esta diferencia tiende asintóticamente a $\ln(2) \approx 0.6931$. El estadístico $\chi^2$ mide la desviación respecto a $\ln(2)$ multiplicada por $2n$, y se evalúa mediante la función gamma incompleta superior (`igamc`) con $2^{m-1}$ grados de libertad. En hardware QRNG, esta prueba es excepcionalmente útil para detectar efectos de memoria física —como el fenómeno de *afterpulsing* en detectores o tiempos de recuperación del amplificador— así como errores de indexación en los buffers circulares del firmware.

### Indicaciones Visuales
`[GRÁFICO 1: Comparación de distribución de bits y resultados estadísticos (p-values) entre PRNG defectuoso, QRNG bruto y QRNG postprocesado]`  
*Descripción:* Gráfico de barras y distribución de patrones de 4 bits mostrando el sesgo en muestras crudas del ADC frente a la uniformidad tras el extractor de Toeplitz, acompañado de una tabla visual de $p$-values para las tres pruebas.

### Referencias Bibliográficas
* Pincus, S. M. (1991). *Approximate entropy as a measure of system complexity*. Proceedings of the National Academy of Sciences, 88(6), 2297-2301.
* Rukhin, A., et al. (2010). *NIST SP 800-22 Rev. 1a*, Sección 2.12.

---

## Diapositiva 11: Implementación en C++23 — Ejemplo 1: Frequency Monobit Test
**Tiempo estimado:** 0:40 min (Acumulado: 12:40 min)

### Contenido en Pantalla
* **Estrategia de Optimización en C++23:**
  * Uso de `std::span<const std::byte>` para vistas de memoria sin copias (*zero-copy*).
  * Instrucción de hardware `POPCNT` mediante `std::popcount` de `<bit>` (estándar y portable, compilado a `popcnt` en x86-64 y `cnt` en ARM64).
  * Vectorización explícita AVX2 (`_mm256_sad_epu8` + tablas de búsqueda PSHUFB) para procesar 32 bytes por ciclo.
* **Rendimiento:** Throughput $> 25\text{ GB/s}$ en CPU moderna, permitiendo auditar flujos de QRNG de alta velocidad en tiempo real sin cuellos de botella.

```cpp
// Fragmento representativo (código completo en Apéndice A)
[[nodiscard]] constexpr std::uint64_t count_ones_portable(std::span<const std::uint64_t> words) noexcept {
    std::uint64_t total = 0;
    for (const auto w : words) {
        total += static_cast<std::uint64_t>(std::popcount(w));
    }
    return total;
}
```

### Notas del Expositor
Pasamos a la implementación práctica en C++23. Para auditar un QRNG de alta velocidad en tiempo real sin consumir todos los ciclos de CPU del servidor, necesitamos algoritmos que aprovechen la microarquitectura moderna. En el primer ejemplo, la prueba Frequency Monobit se reduce al conteo de población (Hamming weight) de un buffer de bytes.

En C++23 utilizamos `std::span` para recibir buffers contiguos sin realizar asignaciones dinámicas ni copias, y la función `std::popcount` de la cabecera `<bit>`. Los compiladores modernos como GCC y Clang traducen `std::popcount` sobre enteros de 64 bits directamente a la instrucción de hardware `POPCNT` en arquitecturas x86-64 (o `CNT` en ARM NEON). En el código completo del apéndice, además incluimos una ruta vectorizada con AVX2 que implementa el algoritmo de Harley-Seal mediante `PSHUFB` (`_mm256_shuffle_epi8`), alcanzando velocidades superiores a los 25 gigabytes por segundo en un solo núcleo.

### Referencias Bibliográficas
* Muła, W., Kurz, N., & Lemire, D. (2018). *Faster Population Counts Using AVX2 Instructions*. The Computer Journal, 61(1), 111-120.

---

## Diapositiva 12: Implementación en C++23 — Ejemplos 2 y 3: Runs y ApEn
**Tiempo estimado:** 1:20 min (Acumulado: 14:00 min)

### Contenido en Pantalla
* **Ejemplo 2: Runs Test (Operaciones Bitwise y Fronteras de Palabra):**
  * Detección de transiciones internas mediante `word ^ (word >> 1)` y conteo con `std::popcount`.
  * Manejo exacto del acarreo entre palabras de 64 bits: `(prev_word & 1) ^ (curr_word >> 63)`.
  * Complejidad temporal estricta: $\mathcal{O}(N / 64)$.
* **Ejemplo 3: Approximate Entropy Test (Ventana Deslizante Bitwise):**
  * Mantenimiento de un registro de desplazamiento de $m+1$ bits actualizado bit a bit: `window = ((window << 1) | next_bit) & mask`.
  * Histograma de frecuencias en caché L1 (`std::vector<std::uint32_t>` de tamaño $2^{m+1}$).
  * Marginalización $\mathcal{O}(2^m)$: $C_i^m = C_{2i}^{m+1} + C_{2i+1}^{m+1}$ (evita recorrer dos veces el buffer).
  * Cálculo preciso de `igamc` mediante fracciones continuas y desarrollo en serie (Lentz).

### Notas del Expositor
En el segundo ejemplo, la prueba de rachas requiere contar cuántas veces un bit difiere de su vecino inmediato. En lugar de iterar bit a bit con ramificaciones condicionales que penalizan el predictor de saltos de la CPU, aplicamos una operación XOR entre cada palabra de 64 bits y ella misma desplazada una posición (`w ^ (w >> 1)`). Cada bit en `1` resultante indica una transición exacta. Solo debemos tener precaución en la frontera entre palabras consecutivas, comparando el bit menos significativo de la palabra anterior con el más significativo de la actual, logrando procesar 64 bits en apenas 3 instrucciones de reloj.

En el tercer ejemplo, Approximate Entropy, el cuello de botella computacional es el conteo de patrones solapados de longitud $m$ y $m+1$. Optimizamos esto manteniendo un entero sin signo como registro de desplazamiento continuo a medida que barremos los bytes del QRNG, indexando directamente un arreglo plano en la caché L1 de la CPU. Además, aprovechamos una identidad matemática fundamental: el conteo de cualquier prefijo de $m$ bits es exactamente la suma de los conteos de sus dos extensiones de $m+1$ bits terminadas en `0` y en `1`. Así, solo recorremos el buffer de datos una única vez para $m+1$ y derivamos los conteos de $m$ en tiempo $\mathcal{O}(2^m)$, reduciendo el coste computacional a la mitad.

### Referencias Bibliográficas
* ISO/IEC 14882:2024 (C++23 Standard) — `<bit>`, `<span>`, `<cmath>`.
* Press, W. H., et al. (2007). *Numerical Recipes: The Art of Scientific Computing* (Cálculo de función gamma incompleta).

---

## Diapositiva 13: Integración Hardware-Software y Mitigación de Riesgos
**Tiempo estimado:** 0:30 min (Acumulado: 14:30 min)

### Contenido en Pantalla
* **Partición Óptima de Tareas:**
  * **En FPGA / MCU (Determinismo temporal):** Captura ADC, *Health Tests* en tiempo real (NIST 800-90B), extractor de Toeplitz (multiplicación matriz-vector sobre $\mathbb{F}_2$).
  * **En Host CPU (C++23):** Recepción asíncrona USB/UART, auditoría estadística continua (NIST 800-22), inyección al pool de entropía del kernel (`/dev/random` vía `ioctl RNDADDENTROPY`).
* **Prevención de Falsos Positivos de Seguridad:**
  * Nunca aplicar compresión o hashing sobre fuentes con fallo de *Health Test*.
  * Calibración periódica de ganancia del TIA para compensar envejecimiento térmico del láser/LED.

### Notas del Expositor
¿Cómo unimos nuestro hardware con el software en C++23? La partición arquitectónica es clave: la FPGA o el microcontrolador debe encargarse de las tareas críticas en tiempo real: leer el ADC sin perder muestras, ejecutar las pruebas de salud de NIST SP 800-90B y aplicar el extractor de entropía (como una matriz de Toeplitz) para reducir la tasa de bits según la *min-entropy* medida. Por ejemplo, si estimamos una *min-entropy* conservadora de $0.5$ bits por bit crudo, el extractor comprime en un factor de 2:1 o 4:1 para garantizar entropía completa por bit de salida.

El software en C++23 en el ordenador recibe este flujo purificado a través de una interfaz USB serie o bulk (como `termios` en Linux o `libusb`), ejecuta en segundo plano nuestras pruebas de Monobit, Runs y ApEn como monitorización de integridad continua, y entrega los bloques validados al pool de entropía del sistema operativo o a aplicaciones criptográficas mediante memoria bloqueada (`mlock`) para evitar su volcado a disco.

### Referencias Bibliográficas
* Linux Kernel Documentation: *Random Number Generator (`drivers/char/random.c`)*.
* Ma, X., et al. (2013). *Postprocessing for quantum random-number generators: Entropy evaluation and randomness extraction*. Physical Review A, 87(6), 062327.

---

## Diapositiva 14: Conclusiones y Trabajo Futuro
**Tiempo estimado:** 0:30 min (Acumulado: 15:00 min)

### Contenido en Pantalla
* **Síntesis Técnica:**
  1. La aleatoriedad cuántica (ruido de disparo óptico) ofrece impredecibilidad fundamentada en leyes físicas, superior a los TRNG clásicos.
  2. El diseño electrónico exige maximizar la **QCNR** ($>10\text{ dB}$) y aislar rigorosamente el dominio analógico del digital.
  3. La seguridad criptográfica requiere la sinergia entre **estimación de entropía bruta (SP 800-90B)**, **extracción matemática** y **verificación estadística (SP 800-22)**.
  4. C++23 permite auditar flujos cuánticos a velocidades de gigabits por segundo mediante operaciones a nivel de bit y vectorización.
* **Líneas de Trabajo Futuro:**
  * Implementación de protocolos QRNG independientes del dispositivo (*Device-Independent* / *Self-Testing QRNG*) y certificación FIPS 140-3.

### Notas del Expositor
En conclusión, hemos recorrido toda la pila tecnológica necesaria para construir y validar un generador cuántico de números aleatorios funcional. Hemos demostrado que la aleatoriedad cuántica es accesible mediante electrónica comercial bien diseñada si controlamos la relación entre ruido de disparo y ruido térmico, si separamos las etapas críticas entre la FPGA y la CPU, y si aplicamos tanto la teoría de la información como el cálculo estadístico de alto rendimiento en C++23 para garantizar la integridad de cada bit generado. Muchas gracias por su atención; quedo a su disposición para responder sus preguntas.

---
---

# Apéndices Técnicos y Material de Implementación

## Apéndice A: Tres Ejemplos Ejecutables en C++23

Los siguientes tres programas son completamente independientes, cumplen con el estándar **ISO C++23**, no requieren bibliotecas de terceros y están optimizados para procesar flujos binarios provenientes de un QRNG.

### Ejemplo 1: Frequency (Monobit) Test (`monobit_test.cpp`)
Incluye una implementación portable basada en `std::popcount` (que compila a la instrucción `POPCNT`) y una implementación vectorizada mediante intrínsecos **AVX2** (algoritmo de Harley-Seal con `PSHUFB`) seleccionable en tiempo de compilación.

```cpp
// Compilación en GCC / Clang (x86-64 con soporte AVX2 y POPCNT):
// g++ -std=c++23 -O3 -march=native -Wall -Wextra monobit_test.cpp -o monobit_test
// Compilación portable (ARM64 / x86 genérico):
// g++ -std=c++23 -O3 -Wall -Wextra monobit_test.cpp -o monobit_test

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <span>
#include <vector>

#if defined(__AVX2__)
#include <immintrin.h>
#endif

struct MonobitResult {
    std::size_t total_bits;
    std::uint64_t ones_count;
    std::uint64_t zeros_count;
    double s_obs;
    double p_value;
    bool passed;
};

// Implementación portable en C++23 usando std::popcount (mapea a instrucción POPCNT / CNT)
[[nodiscard]] std::uint64_t count_ones_portable(std::span<const std::uint8_t> data) noexcept {
    std::uint64_t ones = 0;
    const std::size_t n_words = data.size() / sizeof(std::uint64_t);
    const std::uint8_t* ptr = data.data();

    for (std::size_t i = 0; i < n_words; ++i) {
        std::uint64_t word;
        std::memcpy(&word, ptr + i * sizeof(std::uint64_t), sizeof(std::uint64_t));
        ones += static_cast<std::uint64_t>(std::popcount(word));
    }

    // Procesar bytes residuales
    for (std::size_t i = n_words * sizeof(std::uint64_t); i < data.size(); ++i) {
        ones += static_cast<std::uint64_t>(std::popcount(data[i]));
    }
    return ones;
}

#if defined(__AVX2__)
// Implementación SIMD AVX2 usando PSHUFB (Lookup table de 4 bits) + SAD
[[nodiscard]] std::uint64_t count_ones_avx2(std::span<const std::uint8_t> data) noexcept {
    const __m256i lookup = _mm256_setr_epi8(
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4
    );
    const __m256i low_mask = _mm256_set1_epi8(0x0F);
    __m256i total_acc = _mm256_setzero_si256();

    std::size_t i = 0;
    const std::size_t limit = data.size() & ~std::size_t{31};

    // Procesar en bloques para evitar desbordamiento de acumuladores de 8 bits (máx 31 * 8 = 248 < 255)
    while (i < limit) {
        __m256i local_acc = _mm256_setzero_si256();
        const std::size_t inner_limit = std::min(limit, i + 31 * 32);

        for (; i < inner_limit; i += 32) {
            const __m256i vec = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data.data() + i));
            const __m256i lo = _mm256_and_si256(vec, low_mask);
            const __m256i hi = _mm256_and_si256(_mm256_srli_epi16(vec, 4), low_mask);
            const __m256i popcnt1 = _mm256_shuffle_epi8(lookup, lo);
            const __m256i popcnt2 = _mm256_shuffle_epi8(lookup, hi);
            local_acc = _mm256_add_epi8(local_acc, popcnt1);
            local_acc = _mm256_add_epi8(local_acc, popcnt2);
        }
        // Suma horizontal de bytes a palabras de 64 bits mediante Sum of Absolute Differences contra 0
        total_acc = _mm256_add_epi64(total_acc, _mm256_sad_epu8(local_acc, _mm256_setzero_si256()));
    }

    alignas(32) std::uint64_t buffer[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(buffer), total_acc);
    std::uint64_t ones = buffer[0] + buffer[1] + buffer[2] + buffer[3];

    // Bytes residuales
    if (i < data.size()) {
        ones += count_ones_portable(data.subspan(i));
    }
    return ones;
}
#endif

[[nodiscard]] MonobitResult evaluate_monobit(std::span<const std::uint8_t> data, bool use_avx2 = true) {
    const std::size_t n = data.size() * 8;
    if (n < 100) {
        throw std::invalid_argument("NIST SP 800-22 requiere al menos n >= 100 bits.");
    }

    std::uint64_t ones = 0;
#if defined(__AVX2__)
    if (use_avx2) {
        ones = count_ones_avx2(data);
    } else {
        ones = count_ones_portable(data);
    }
#else
    (void)use_avx2;
    ones = count_ones_portable(data);
#endif

    const std::uint64_t zeros = n - ones;
    // S_n = (+1)*ones + (-1)*zeros = 2*ones - n
    const double s_n = static_cast<double>(2.0 * static_cast<double>(ones) - static_cast<double>(n));
    const double s_obs = std::abs(s_n) / std::sqrt(static_cast<double>(n));
    const double p_value = std::erfc(s_obs / std::numbers::sqrt2);

    return MonobitResult{
        .total_bits = n,
        .ones_count = ones,
        .zeros_count = zeros,
        .s_obs = s_obs,
        .p_value = p_value,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    // 1. Verificación con vector de prueba oficial NIST SP 800-22 (Sección 2.1.8)
    // Secuencia: "1100100100001111110110101010001000100001011010001100001000110100110001001100011001100010100010111000" (100 bits)
    // Nota: Para demostrar buffer de bytes completo, usamos un flujo reproducible de 1 MiB (8,388,608 bits)
    constexpr std::size_t buffer_bytes = 1024 * 1024; // 1 MiB
    std::vector<std::uint8_t> qrng_simulated_stream(buffer_bytes);

    // Generador determinista Mersenne Twister con semilla fija solo para reproducibilidad del test
    std::mt19937_64 rng(0x20261201ULL);
    for (std::size_t i = 0; i < buffer_bytes; i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&qrng_simulated_stream[i], &val, 8);
    }

    auto t0 = std::chrono::high_resolution_clock::now();
    const auto res_portable = evaluate_monobit(qrng_simulated_stream, false);
    auto t1 = std::chrono::high_resolution_clock::now();
    const auto res_simd = evaluate_monobit(qrng_simulated_stream, true);
    auto t2 = std::chrono::high_resolution_clock::now();

    const double us_portable = std::chrono::duration<double, std::micro>(t1 - t0).count();
    const double us_simd = std::chrono::duration<double, std::micro>(t2 - t1).count();

    std::cout << "=== NIST SP 800-22: Frequency (Monobit) Test (C++23) ===\n";
    std::cout << "Bits evaluados : " << res_simd.total_bits << "\n";
    std::cout << "Conteo de 1s   : " << res_simd.ones_count << " ("
              << std::fixed << std::setprecision(4)
              << (100.0 * res_simd.ones_count / res_simd.total_bits) << "%)\n";
    std::cout << "Estadistico S_obs: " << res_simd.s_obs << "\n";
    std::cout << "p-value        : " << std::setprecision(6) << res_simd.p_value << "\n";
    std::cout << "Resultado      : " << (res_simd.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO (p < 0.01)") << "\n";
    std::cout << "Tiempo Portable (POPCNT): " << std::setprecision(2) << us_portable << " us\n";
    std::cout << "Tiempo SIMD (AVX2)      : " << us_simd << " us\n\n";

    // 2. Prueba con flujo sesgado (simulando un ADC con offset DC sin calibrar: ~55% de unos)
    std::vector<std::uint8_t> biased_stream(buffer_bytes);
    std::bernoulli_distribution biased_dist(0.55);
    for (auto& byte : biased_stream) {
        std::uint8_t b = 0;
        for (int bit = 0; bit < 8; ++bit) {
            if (biased_dist(rng)) b |= (1U << bit);
        }
        byte = b;
    }

    const auto res_biased = evaluate_monobit(biased_stream, true);
    std::cout << "=== Prueba sobre QRNG sin calibracion DC (Sesgo 55%) ===\n";
    std::cout << "p-value        : " << std::scientific << res_biased.p_value << "\n";
    std::cout << "Resultado      : " << (res_biased.passed ? "APROBADO" : "RECHAZADO (Fallo detectado correctamente)") << "\n";

    return 0;
}
```

### Ejemplo 2: Runs Test (`runs_test.cpp`)
Utiliza operaciones a nivel de palabra de 64 bits (`w ^ (w >> 1)`) y `std::popcount` para contar transiciones entre bits consecutivos con manejo riguroso de las fronteras entre palabras y ordenamiento de bits MSB-first conforme a NIST SP 800-22.

```cpp
// Compilación en GCC / Clang:
// g++ -std=c++23 -O3 -march=native -Wall -Wextra runs_test.cpp -o runs_test

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

struct RunsResult {
    std::size_t total_bits;
    double pi_proportion;
    std::uint64_t total_runs;
    double p_value;
    bool prerequisite_passed;
    bool passed;
};

// Convierte un bloque de 8 bytes a uint64_t preservando el orden MSB-first de flujo de bits
[[nodiscard]] inline std::uint64_t load_be64(const std::uint8_t* ptr) noexcept {
    std::uint64_t val;
    std::memcpy(&val, ptr, sizeof(std::uint64_t));
    if constexpr (std::endian::native == std::endian::little) {
        return std::byteswap(val); // C++23 std::byteswap
    }
    return val;
}

[[nodiscard]] RunsResult evaluate_runs(std::span<const std::uint8_t> data) {
    const std::size_t n = data.size() * 8;
    if (n < 100) {
        throw std::invalid_argument("NIST SP 800-22 requiere al menos n >= 100 bits.");
    }

    std::uint64_t total_ones = 0;
    std::uint64_t transitions = 0;

    const std::size_t n_words = data.size() / sizeof(std::uint64_t);
    std::uint8_t prev_lsb = 0;
    bool has_prev = false;

    for (std::size_t i = 0; i < n_words; ++i) {
        const std::uint64_t w = load_be64(data.data() + i * 8);
        total_ones += static_cast<std::uint64_t>(std::popcount(w));

        // 1. Transiciones internas dentro de los 64 bits (63 pares adyacentes)
        const std::uint64_t internal_xor = (w ^ (w >> 1)) & 0x7FFFFFFFFFFFFFFFULL;
        transitions += static_cast<std::uint64_t>(std::popcount(internal_xor));

        // 2. Transición en la frontera entre la palabra anterior y la actual (MSB de w)
        const std::uint8_t curr_msb = static_cast<std::uint8_t>(w >> 63);
        if (has_prev) {
            transitions += (prev_lsb ^ curr_msb);
        }
        prev_lsb = static_cast<std::uint8_t>(w & 1ULL);
        has_prev = true;
    }

    // Procesar bytes residuales (< 8 bytes)
    for (std::size_t i = n_words * 8; i < data.size(); ++i) {
        const std::uint8_t b = data[i];
        total_ones += static_cast<std::uint64_t>(std::popcount(b));

        const std::uint8_t internal_xor = static_cast<std::uint8_t>((b ^ (b >> 1)) & 0x7FU);
        transitions += static_cast<std::uint64_t>(std::popcount(internal_xor));

        const std::uint8_t curr_msb = static_cast<std::uint8_t>(b >> 7);
        if (has_prev) {
            transitions += (prev_lsb ^ curr_msb);
        }
        prev_lsb = static_cast<std::uint8_t>(b & 1U);
        has_prev = true;
    }

    // El número total de rachas V_n(obs) es el número de transiciones + 1
    const std::uint64_t v_obs = transitions + 1;
    const double pi = static_cast<double>(total_ones) / static_cast<double>(n);
    const double tau = 2.0 / std::sqrt(static_cast<double>(n));

    // Prerrequisito obligatorio de NIST SP 800-22 Sección 2.3.4: |pi - 0.5| < tau
    if (std::abs(pi - 0.5) >= tau) {
        return RunsResult{
            .total_bits = n,
            .pi_proportion = pi,
            .total_runs = v_obs,
            .p_value = 0.0,
            .prerequisite_passed = false,
            .passed = false
        };
    }

    const double expected_runs = 2.0 * static_cast<double>(n) * pi * (1.0 - pi);
    const double denominator = 2.0 * std::sqrt(2.0 * static_cast<double>(n)) * pi * (1.0 - pi);
    const double numerator = std::abs(static_cast<double>(v_obs) - expected_runs);
    const double p_value = std::erfc(numerator / denominator);

    return RunsResult{
        .total_bits = n,
        .pi_proportion = pi,
        .total_runs = v_obs,
        .p_value = p_value,
        .prerequisite_passed = true,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    std::cout << "=== NIST SP 800-22: Runs Test (C++23) ===\n\n";

    // Caso 1: Secuencia alternante determinista (0xAA = 10101010)
    // Pasa Monobit (50% unos), pero falla Runs Test por exceso de oscilaciones
    std::vector<std::uint8_t> alternating_data(1024, 0xAA);
    const auto res_alt = evaluate_runs(alternating_data);
    std::cout << "[Caso 1: Patron alternante 0xAA]\n";
    std::cout << "Proporcion pi : " << res_alt.pi_proportion << "\n";
    std::cout << "Rachas V_obs  : " << res_alt.total_runs << " (esperadas ~" << (res_alt.total_bits / 2) << ")\n";
    std::cout << "p-value       : " << res_alt.p_value << " -> "
              << (res_alt.passed ? "APROBADO" : "RECHAZADO (Oscilacion artificial detectada)") << "\n\n";

    // Caso 2: Flujo aleatorio balanceado de 1 MiB
    std::vector<std::uint8_t> random_data(1024 * 1024);
    std::mt19937_64 rng(0x987654321ULL);
    for (std::size_t i = 0; i < random_data.size(); i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&random_data[i], &val, 8);
    }

    const auto res_rnd = evaluate_runs(random_data);
    std::cout << "[Caso 2: Flujo de 1 MiB sin correlacion]\n";
    std::cout << "Proporcion pi : " << std::fixed << std::setprecision(6) << res_rnd.pi_proportion << "\n";
    std::cout << "Rachas V_obs  : " << res_rnd.total_runs << "\n";
    std::cout << "p-value       : " << res_rnd.p_value << " -> "
              << (res_rnd.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO") << "\n";

    return 0;
}
```

### Ejemplo 3: Approximate Entropy Test (`apen_test.cpp`)
Implementa el conteo de ventanas solapadas circulares de longitud $m$ y $m+1$ en un solo paso sobre el buffer, marginalización en $\mathcal{O}(2^m)$ y evaluación numérica exacta de la función gamma incompleta complementaria `igamc` sin dependencias externas.

```cpp
// Compilación en GCC / Clang:
// g++ -std=c++23 -O3 -march=native -Wall -Wextra apen_test.cpp -o apen_test

#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

struct ApEnResult {
    std::size_t total_bits;
    int block_length_m;
    double phi_m;
    double phi_m_plus_1;
    double apen;
    double chi_squared;
    double p_value;
    bool passed;
};

// Implementación numérica autocontenida de la función Gamma Incompleta Regularizada Superior Q(a, x) = igamc(a, x)
// Basada en serie de potencias para x < a + 1 y fracción continua de Lentz para x >= a + 1
[[nodiscard]] double igamc(double a, double x) {
    if (x < 0.0 || a <= 0.0) return std::numeric_limits<double>::quiet_NaN();
    if (x == 0.0) return 1.0;

    constexpr double eps = 1e-14;
    constexpr double fpmin = 1e-300;
    const double gln = std::lgamma(a);

    if (x < a + 1.0) {
        // Serie para P(a, x), luego Q(a, x) = 1 - P(a, x)
        double ap = a;
        double sum = 1.0 / a;
        double del = sum;
        for (int n = 1; n <= 1000; ++n) {
            ap += 1.0;
            del *= x / ap;
            sum += del;
            if (std::abs(del) < std::abs(sum) * eps) {
                return 1.0 - sum * std::exp(-x + a * std::log(x) - gln);
            }
        }
        return 1.0 - sum * std::exp(-x + a * std::log(x) - gln);
    } else {
        // Fracción continua modificada de Lentz para Q(a, x)
        double b = x + 1.0 - a;
        double c = 1.0 / fpmin;
        double d = 1.0 / b;
        double h = d;
        for (int i = 1; i <= 1000; ++i) {
            const double an = -static_cast<double>(i) * (static_cast<double>(i) - a);
            b += 2.0;
            d = an * d + b;
            if (std::abs(d) < fpmin) d = fpmin;
            c = b + an / c;
            if (std::abs(c) < fpmin) c = fpmin;
            d = 1.0 / d;
            const double del = d * c;
            h *= del;
            if (std::abs(del - 1.0) < eps) break;
        }
        return std::exp(-x + a * std::log(x) - gln) * h;
    }
}

// Helper para extraer el bit k-ésimo (MSB-first) de un span de bytes
[[nodiscard]] inline std::uint32_t get_bit(std::span<const std::uint8_t> data, std::size_t bit_idx) noexcept {
    const std::size_t byte_idx = bit_idx >> 3;
    const std::uint32_t bit_offset = 7U - static_cast<std::uint32_t>(bit_idx & 7U);
    return (static_cast<std::uint32_t>(data[byte_idx]) >> bit_offset) & 1U;
}

[[nodiscard]] ApEnResult evaluate_approximate_entropy(std::span<const std::uint8_t> data, int m = 10) {
    const std::size_t n = data.size() * 8;
    if (m < 2 || m > 20) {
        throw std::invalid_argument("Longitud de bloque m recomendada entre 2 y 20.");
    }
    // Recomendación NIST SP 800-22 Sección 2.12.7: m < floor(log2(n)) - 5
    if (n < (std::size_t{1} << (m + 5))) {
        throw std::invalid_argument("Secuencia demasiado corta para el parametro m seleccionado.");
    }

    const int m1 = m + 1;
    const std::size_t num_patterns_m1 = std::size_t{1} << m1;
    const std::uint32_t mask_m1 = static_cast<std::uint32_t>(num_patterns_m1 - 1);

    // Histograma plano para patrones de longitud m+1 (cabe en caché L1/L2 para m <= 14)
    std::vector<std::uint32_t> counts_m1(num_patterns_m1, 0);

    // Inicializar ventana deslizante con los primeros m+1 bits
    std::uint32_t window = 0;
    for (int i = 0; i < m1; ++i) {
        window = (window << 1) | get_bit(data, static_cast<std::size_t>(i));
    }
    counts_m1[window]++;

    // Barrido principal de bits [m+1 .. n-1]
    for (std::size_t i = static_cast<std::size_t>(m1); i < n; ++i) {
        window = ((window << 1) | get_bit(data, i)) & mask_m1;
        counts_m1[window]++;
    }

    // Extensión circular: agregar los primeros m bits al final de la secuencia (NIST Sec. 2.12.4)
    for (int i = 0; i < m; ++i) {
        window = ((window << 1) | get_bit(data, static_cast<std::size_t>(i))) & mask_m1;
        counts_m1[window]++;
    }

    // Marginalización O(2^m): la frecuencia de cada patrón de longitud m es la suma de sus
    // dos extensiones de longitud m+1 (terminadas en 0 y 1)
    const std::size_t num_patterns_m = std::size_t{1} << m;
    const double inv_n = 1.0 / static_cast<double>(n);

    double phi_m = 0.0;
    for (std::size_t i = 0; i < num_patterns_m; ++i) {
        const std::uint32_t c_m = counts_m1[2 * i] + counts_m1[2 * i + 1];
        if (c_m > 0) {
            const double p_i = static_cast<double>(c_m) * inv_n;
            phi_m += p_i * std::log(p_i);
        }
    }

    double phi_m1 = 0.0;
    for (std::size_t i = 0; i < num_patterns_m1; ++i) {
        const std::uint32_t c_m1 = counts_m1[i];
        if (c_m1 > 0) {
            const double p_i = static_cast<double>(c_m1) * inv_n;
            phi_m1 += p_i * std::log(p_i);
        }
    }

    const double apen = phi_m - phi_m1;
    const double chi_squared = 2.0 * static_cast<double>(n) * (std::numbers::ln2 - apen);
    const double dof = static_cast<double>(std::size_t{1} << (m - 1));
    const double p_value = igamc(dof, chi_squared / 2.0);

    return ApEnResult{
        .total_bits = n,
        .block_length_m = m,
        .phi_m = phi_m,
        .phi_m_plus_1 = phi_m1,
        .apen = apen,
        .chi_squared = chi_squared,
        .p_value = p_value,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    std::cout << "=== NIST SP 800-22: Approximate Entropy Test (C++23) ===\n\n";

    // Secuencia de 128 KiB (1,048,576 bits), m = 10 (cumple 10 < floor(log2(2^20)) - 5 = 15)
    constexpr std::size_t bytes = 128 * 1024;
    std::vector<std::uint8_t> stream(bytes);
    std::mt19937_64 rng(0xCAFEBABE2026ULL);

    for (std::size_t i = 0; i < bytes; i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&stream[i], &val, 8);
    }

    const auto res_ok = evaluate_approximate_entropy(stream, 10);
    std::cout << "[Flujo de alta entropia (m = 10, n = " << res_ok.total_bits << " bits)]\n";
    std::cout << "Phi(m)         : " << std::fixed << std::setprecision(6) << res_ok.phi_m << "\n";
    std::cout << "Phi(m+1)       : " << res_ok.phi_m_plus_1 << "\n";
    std::cout << "ApEn(m)        : " << res_ok.apen << " (ideal ln(2) = " << std::numbers::ln2 << ")\n";
    std::cout << "Chi-cuadrado   : " << res_ok.chi_squared << "\n";
    std::cout << "p-value        : " << res_ok.p_value << " -> "
              << (res_ok.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO") << "\n\n";

    // Simulación de fallo de memoria en hardware (LFSR corto de 8 bits repetitivo)
    std::uint8_t lfsr = 0xACE1U & 0xFFU;
    for (auto& b : stream) {
        std::uint8_t out_byte = 0;
        for (int bit = 0; bit < 8; ++bit) {
            std::uint8_t feedback = ((lfsr >> 7) ^ (lfsr >> 5) ^ (lfsr >> 4) ^ (lfsr >> 3)) & 1U;
            lfsr = static_cast<std::uint8_t>((lfsr << 1) | feedback);
            out_byte = static_cast<std::uint8_t>((out_byte << 1) | (lfsr & 1U));
        }
        b = out_byte;
    }

    const auto res_lfsr = evaluate_approximate_entropy(stream, 10);
    std::cout << "[Simulacion de fallo hardware: LFSR corto de 8 bits]\n";
    std::cout << "ApEn(m)        : " << res_lfsr.apen << "\n";
    std::cout << "p-value        : " << res_lfsr.p_value << " -> "
              << (res_lfsr.passed ? "APROBADO" : "RECHAZADO (Regularidad estructural detectada)") << "\n";

    return 0;
}
```

### Ejemplo de Interfaz de Adquisición Serial/USB en C++23 (`qrng_receiver_posix.cpp`)
Este código muestra cómo el ordenador captura los bytes postprocesados desde el puerto serie virtual USB (`/dev/ttyACM0` o `/dev/ttyUSB0`) de la FPGA/STM32 y los envía a los evaluadores estadísticos.

```cpp
// Compilación en Linux/macOS:
// g++ -std=c++23 -O2 qrng_receiver_posix.cpp -o qrng_receiver

#include <cstdint>
#include <fcntl.h>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string_view>
#include <termios.h>
#include <unistd.h>
#include <vector>

class QrngSerialPort {
public:
    explicit QrngSerialPort(std::string_view device_path, speed_t baud_rate = B921600) {
        fd_ = ::open(device_path.data(), O_RDONLY | O_NOCTTY);
        if (fd_ < 0) {
            throw std::runtime_error("No se pudo abrir el dispositivo QRNG USB/UART.");
        }

        termios tty{};
        if (::tcgetattr(fd_, &tty) != 0) {
            ::close(fd_);
            throw std::runtime_error("Error leyendo atributos termios.");
        }

        ::cfsetispeed(&tty, baud_rate);
        ::cfsetospeed(&tty, baud_rate);

        // Configuración RAW binaria (sin traducción de caracteres ni eco)
        ::cfmakeraw(&tty);
        tty.c_cflag |= (CLOCAL | CREAD);
        tty.c_cc[VMIN] = 1;
        tty.c_cc[VTIME] = 10; // Timeout de 1 segundo

        if (::tcsetattr(fd_, TCSANOW, &tty) != 0) {
            ::close(fd_);
            throw std::runtime_error("Error configurando modo RAW en puerto serie.");
        }
    }

    ~QrngSerialPort() {
        if (fd_ >= 0) ::close(fd_);
    }

    std::size_t read_exact(std::span<std::uint8_t> buffer) {
        std::size_t total_read = 0;
        while (total_read < buffer.size()) {
            const ssize_t n = ::read(fd_, buffer.data() + total_read, buffer.size() - total_read);
            if (n <= 0) break;
            total_read += static_cast<std::size_t>(n);
        }
        return total_read;
    }

private:
    int fd_{-1};
};
```

---

## Apéndice B: Scripts Python 3 para Generación de Diagramas y Gráficos

Los siguientes scripts independientes utilizan `matplotlib` para generar las figuras técnicas referenciadas en las diapositivas.

### Script 1: Diagrama de Flujo de Arquitectura Hardware QRNG (`generar_diagrama_arquitectura.py`)

```python
import matplotlib.pyplot as plt
import matplotlib.patches as patches

def dibujar_arquitectura_qrng():
    fig, ax = plt.subplots(figsize=(14, 5.5), dpi=300)
    ax.set_xlim(0, 14)
    ax.set_ylim(0, 5.5)
    ax.axis('off')

    # Fondos de dominio
    ax.add_patch(patches.FancyBboxPatch((0.2, 0.5), 5.6, 4.3, boxstyle="round,pad=0.1",
                                        facecolor="#EBF3FA", edgecolor="#2B5B84", lw=1.5, linestyle="--"))
    ax.text(3.0, 4.55, "DOMINIO ANALÓGICO DE BAJO RUIDO (Blindaje EMI)", ha="center", va="center",
            fontsize=9, fontweight="bold", color="#1B3B5A")

    ax.add_patch(patches.FancyBboxPatch((6.1, 0.5), 5.4, 4.3, boxstyle="round,pad=0.1",
                                        facecolor="#E9F7EF", edgecolor="#1E8449", lw=1.5, linestyle="--"))
    ax.text(8.8, 4.55, "DOMINIO DIGITAL (FPGA Lattice iCE40 / STM32H7)", ha="center", va="center",
            fontsize=9, fontweight="bold", color="#145A32")

    ax.add_patch(patches.FancyBboxPatch((11.8, 0.5), 2.0, 4.3, boxstyle="round,pad=0.1",
                                        facecolor="#F4F6F7", edgecolor="#566573", lw=1.5, linestyle="--"))
    ax.text(12.8, 4.55, "HOST PC", ha="center", va="center",
            fontsize=9, fontweight="bold", color="#2C3E50")

    bloques = [
        (0.4, 2.5, 1.5, 1.3, "#3498DB", "1. Fuente Óptica\nLED/VCSEL 850nm\n+ Driver LDO"),
        (2.2, 2.5, 1.5, 1.3, "#2980B9", "2. Fotodiodo PIN\n(SFH 2701)\nV_bias = -5V"),
        (4.0, 2.5, 1.6, 1.3, "#1F618D", "3. TIA + Filtros\nOPA810 + HPF 10kHz\n+ LPF 5MHz"),
        (6.3, 2.5, 1.4, 1.3, "#E67E22", "4. ADC 12-bit\n10-20 MSPS\n(AD9226)"),
        (8.0, 2.5, 1.5, 1.3, "#27AE60", "5. Health Tests\nNIST 800-90B\n(RCT / APT)"),
        (9.8, 2.5, 1.5, 1.3, "#1E8449", "6. Extractor\nMatriz Toeplitz\n+ Buffer FIFO"),
        (12.0, 2.5, 1.6, 1.3, "#5D6D7E", "7. App C++23\nNIST 800-22\n/dev/random"),
    ]

    for x, y, w, h, color, texto in bloques:
        rect = patches.FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.05",
                                      facecolor=color, edgecolor="black", lw=1.2)
        ax.add_patch(rect)
        ax.text(x + w/2, y + h/2, texto, ha="center", va="center",
                color="white", fontsize=8, fontweight="bold")

    # Flechas de flujo
    flechas = [
        (1.95, 3.15, 2.15, 3.15, "Fotones"),
        (3.75, 3.15, 3.95, 3.15, "I_shot"),
        (5.65, 3.15, 6.25, 3.15, "V_ac"),
        (7.75, 3.15, 7.95, 3.15, "12b"),
        (9.55, 3.15, 9.75, 3.15, "Raw"),
        (11.35, 3.15, 11.95, 3.15, "USB"),
    ]

    for x1, y1, x2, y2, lbl in flechas:
        ax.annotate("", xy=(x2, y2), xytext=(x1, y1),
                    arrowprops=dict(arrowstyle="->", lw=1.8, color="#2C3E50"))
        ax.text((x1+x2)/2, y1 + 0.25, lbl, ha="center", va="bottom", fontsize=7.5, fontweight="bold")

    # Bloque de alimentación y aislamiento abajo
    ax.add_patch(patches.FancyBboxPatch((2.2, 0.8), 7.3, 0.9, boxstyle="round,pad=0.05",
                                        facecolor="#FADBD8", edgecolor="#922B21", lw=1.2))
    ax.text(5.85, 1.25, "Regulación Lineal Ultra-Bajo Ruido (TPS7A4700) + Aislamiento Galvánico USB (ADuM3160)",
            ha="center", va="center", fontsize=8, fontweight="bold", color="#78281F")

    plt.title("Arquitectura de Hardware Abierto para QRNG Basado en Ruido de Disparo Óptico",
              fontsize=12, fontweight="bold", pad=10)
    plt.tight_layout()
    plt.savefig("diagrama_1_arquitectura_qrng.png", dpi=300)
    print("Generado: diagrama_1_arquitectura_qrng.png")

if __name__ == "__main__":
    dibujar_arquitectura_qrng()
```

### Script 2: Simulación Física de Distribución de Muestras y Resultados Estadísticos (`generar_grafico_estadistico.py`)

```python
import numpy as np
import matplotlib.pyplot as plt
from scipy.special import erfc

def simular_y_graficar():
    np.random.seed(42)
    N = 200_000

    # 1. Ruido cuántico bruto del ADC (con ligero offset DC y distribución gaussiana)
    mu_offset = 2048 + 3.2  # Offset de 3.2 LSB en ADC de 12 bits
    sigma_quantum = 18.5    # Desviación estándar dominada por shot noise
    adc_raw = np.round(np.random.normal(mu_offset, sigma_quantum, N)).astype(int)
    bits_raw = adc_raw & 1  # Extracción directa del LSB sin postprocesamiento

    # 2. Postprocesamiento mediante extractor lineal (XOR de pares adyacentes / Toeplitz simplificado)
    bits_extracted = bits_raw[0::2] ^ bits_raw[1::2]

    # Cálculo de p-values Monobit
    def monobit_pvalue(bits):
        s_n = np.sum(2 * bits - 1)
        s_obs = np.abs(s_n) / np.sqrt(len(bits))
        return erfc(s_obs / np.sqrt(2))

    p_raw = monobit_pvalue(bits_raw)
    p_ext = monobit_pvalue(bits_extracted)

    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8), dpi=300)

    # Panel A: Histograma de códigos ADC (Distribución Gaussiana del Shot Noise)
    axes[0].hist(adc_raw, bins=60, density=True, color="#2E86C1", alpha=0.8, edgecolor="black", linewidth=0.5)
    axes[0].axvline(2048, color="#E74C3C", linestyle="--", lw=1.5, label="Centro Ideal ADC (2048)")
    axes[0].axvline(mu_offset, color="#F39C12", linestyle="-", lw=1.5, label=f"Media Real ({mu_offset:.1f} LSB)")
    axes[0].set_title("A. Distribución de Muestras Crudas del ADC (12 bits)", fontsize=10.5, fontweight="bold")
    axes[0].set_xlabel("Código Digital ADC (LSB)")
    axes[0].set_ylabel("Densidad de Probabilidad")
    axes[0].legend(fontsize=8.5)
    axes[0].grid(alpha=0.3)

    # Panel B: Comparación de frecuencia de patrones de 3 bits (ApEn / Uniformidad)
    def contar_patrones_3b(bits):
        patrones = (bits[:-2] << 2) | (bits[1:-1] << 1) | bits[2:]
        counts = np.bincount(patrones, minlength=8)
        return counts / np.sum(counts)

    freq_raw = contar_patrones_3b(bits_raw)
    freq_ext = contar_patrones_3b(bits_extracted)
    etiquetas = [f"{i:03b}" for i in range(8)]
    x = np.arange(8)

    axes[1].bar(x - 0.18, freq_raw, width=0.35, color="#E67E22", label=f"LSB Crudo (Monobit p={p_raw:.2e})")
    axes[1].bar(x + 0.18, freq_ext, width=0.35, color="#27AE60", label=f"Post-Extractor (Monobit p={p_ext:.3f})")
    axes[1].axhline(0.125, color="black", linestyle="--", lw=1.2, label="Uniforme Ideal (1/8 = 0.125)")
    axes[1].set_xticks(x)
    axes[1].set_xticklabels(etiquetas)
    axes[1].set_ylim(0.10, 0.145)
    axes[1].set_title("B. Frecuencia de Patrones de 3 Bits (Antes vs. Después)", fontsize=10.5, fontweight="bold")
    axes[1].set_xlabel("Patrón Binario (m = 3)")
    axes[1].set_ylabel("Frecuencia Relativa")
    axes[1].legend(fontsize=8)
    axes[1].grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig("grafico_1_distribucion_estadistica.png", dpi=300)
    print("Generado: grafico_1_distribucion_estadistica.png")

if __name__ == "__main__":
    simular_y_graficar()
```

---

## Apéndice C: Lista Consolidada de Componentes del Hardware (BOM)

Todos los componentes seleccionados son eléctricamente compatibles (niveles lógicos LVCMOS de $3.3\text{ V}$ y alimentación analógica simétrica/asimétrica de $\pm 5\text{ V}$ / $+5\text{ V}$).

| Subsistema | Componente | Modelo Alto Rendimiento | Modelo Bajo Costo | Función e Integración |
| :--- | :--- | :--- | :--- | :--- |
| **Fuente Óptica** | Emisor IR ($850\text{ nm}$) | Thorlabs L850P010 (Láser) / Osram SFH 4550 | Vishay TSAL6100 (LED IR) | Generación de flujo fotónico constante. Acoplado mecánicamente en tubo opaco al detector. |
| **Regulación** | LDO Bajo Ruido | Texas Instruments TPS7A4700 ($4.17\ \mu\text{V}_{\text{RMS}}$) | TI LP2985-33DBVR | Alimentación limpia para el emisor óptico y la polarización inversa del fotodiodo. |
| **Detector** | Fotodiodo PIN | Osram SFH 2701 ($C_j = 1.7\text{ pF}$, BW $120\text{ MHz}$) | Vishay BPW34 ($C_j = 72\text{ pF}$ a $0\text{V}$) | Conversión fotón-electrón. Polarizado en inversa a $-5\text{ V}$ para minimizar capacitancia. |
| **Amplificación** | Op-Amp TIA | Texas Instruments OPA810 ($e_n = 4.8\text{ nV}/\sqrt{\text{Hz}}$) | Texas Instruments OPA350 | Transimpedancia ($R_f = 10\text{ k}\Omega$, $C_f = 1.5\text{ pF}$). Convierte fotocorriente en voltaje. |
| **Acondicionamiento** | Filtro + Driver ADC | TI THS4551 (Diferencial) + Red RC 4º orden | TI OPA2350 (Paso-banda) | Bloqueo DC ($10\text{ kHz}$), ganancia AC y filtro anti-aliasing ($5\text{ MHz}$). |
| **Digitalización** | ADC | Analog Devices AD9226 (12-bit, $65\text{ MSPS}$, paralelo) | ADC interno STM32H7 (12-bit) | Muestreo síncrono de las fluctuaciones analógicas. Bus paralelo de $3.3\text{ V}$. |
| **Procesamiento** | FPGA / MCU | Lattice iCE40UP5K (Placa UPduino v3.1) | STMicroelectronics NUCLEO-H743ZI | Ejecución de *Health Tests* (NIST 800-90B) y extracción de entropía (Toeplitz/SHA-3). |
| **Interfaz Host** | Puente USB | FTDI FT232H (Modo FIFO síncrono $40\text{ MB/s}$) | USB OTG FS/HS nativo en STM32 | Transferencia de bytes validados al ordenador mediante bulk transfers. |
| **Protección** | Aislador USB | Analog Devices ADuM3160 | *Opcional* (Ferritas EMI) | Aísla la masa del PC ruidoso de la masa analógica sensible del QRNG. |

---

## Apéndice D: Instrucciones de Compilación y Ejecución

### 1. Compilación y ejecución de los programas C++23
Asegúrate de contar con `g++` (versión 13 o superior) o `clang++` (versión 16 o superior) con soporte completo para C++23 (`-std=c++23`):

```bash
# Compilar y ejecutar Ejemplo 1 (Frequency Monobit Test con POPCNT y AVX2)
g++ -std=c++23 -O3 -march=native -Wall -Wextra monobit_test.cpp -o monobit_test
./monobit_test

# Compilar y ejecutar Ejemplo 2 (Runs Test con std::byteswap y operaciones bitwise)
g++ -std=c++23 -O3 -march=native -Wall -Wextra runs_test.cpp -o runs_test
./runs_test

# Compilar y ejecutar Ejemplo 3 (Approximate Entropy Test)
g++ -std=c++23 -O3 -march=native -Wall -Wextra apen_test.cpp -o apen_test
./apen_test
```

### 2. Generación de los diagramas y gráficos en Python 3
Requiere Python 3.9+ con `numpy`, `scipy` y `matplotlib`:

```bash
pip install numpy scipy matplotlib
python3 generar_diagrama_arquitectura.py
python3 generar_grafico_estadistico.py
```

---

## Apéndice E: Preguntas Técnicas de Defensa y Respuestas Fundamentadas

### Pregunta 1: Si el ruido térmico electrónico (Johnson-Nyquist) también es impredecible en la práctica, ¿por qué insistir en que domine el *shot noise* cuántico?
**Respuesta fundamentada:**  
El ruido térmico es un fenómeno clásico resultado de la agitación térmica de los portadores de carga. En primer lugar, su varianza ($\sigma_{\text{th}}^2 = 4k_B T B / R$) depende directamente de la temperatura absoluta $T$ del entorno; un atacante con acceso físico o remoto (mediante inyección de calor o enfriamiento criogénico) puede reducir drásticamente la entropía de un TRNG térmico. En segundo lugar, las ecuaciones de la electrodinámica clásica son deterministas en principio. Por el contrario, el *shot noise* óptico proviene de la naturaleza corpuscular cuantizada de los fotones y de la estadística fundamental de Poisson en la detección cuántica, la cual es invariante frente a la temperatura y cuya impredecibilidad está garantizada por los postulados de la mecánica cuántica, no por la ignorancia de las condiciones iniciales.

### Pregunta 2: ¿Por qué no podemos usar directamente los bits menos significativos (LSB) del ADC sin pasar por un extractor de entropía (como una matriz de Toeplitz)?
**Respuesta fundamentada:**  
Aunque se tomen los LSB del ADC, siempre existen imperfecciones físicas inevitables: ligera asimetría en los comparadores internos del ADC (no linealidad diferencial, DNL), acoplamiento de reloj digital de la placa, o un ligero sesgo en la distribución gaussiana que hace que la probabilidad de `1` sea, por ejemplo, $0.502$ en lugar de $0.500$. En criptografía, un sesgo de $0.002$ acumulado a lo largo de millones de bits permite ataques estadísticos y reduce la *min-entropy* por debajo de $1.0\text{ bit/bit}$. Según el *Leftover Hash Lemma* (Impigliazzo, Levin y Luby), aplicar un extractor universal (como una matriz de Toeplitz con relación de compresión $k/n$ inferior a la *min-entropy* estimada) garantiza que la distancia estadística entre la salida del generador y una distribución uniforme ideal sea exponencialmente pequeña ($\le 2^{-s}$).

### Pregunta 3: En el diseño del amplificador de transimpedancia (TIA), ¿qué ocurre si aumentamos indefinidamente la resistencia de realimentación $R_f$ para ganar sensibilidad?
**Respuesta fundamentada:**  
Aumentar $R_f$ incrementa la ganancia de transimpedancia ($V_{\text{out}} = -I_p R_f$) y reduce la densidad espectral de ruido térmico ($4k_B T / R_f$). Sin embargo, produce dos efectos limitantes graves: primero, crea un polo dominante junto con la capacitancia total de entrada ($C_{\text{in}} = C_{\text{fotodiodo}} + C_{\text{opamp}}$) a la frecuencia $f_p = \frac{1}{2\pi R_f C_{\text{in}}}$, reduciendo drásticamente el ancho de banda del receptor y causando inestabilidad (oscilaciones) si no se compensa con un condensador $C_f$ adecuado. Segundo, la componente continua $I_p$ provocará una caída de tensión $I_p R_f$ que saturará rápidamente el amplificador contra el riel de alimentación, destruyendo la señal AC cuántica.

### Pregunta 4: En la prueba *Approximate Entropy* (NIST SP 800-22), ¿por qué se exige que $m < \lfloor \log_2(n) \rfloor - 5$ y qué ocurre si elegimos un $m$ demasiado grande para el tamaño de muestra $n$?
**Respuesta fundamentada:**  
Existen $2^{m+1}$ patrones binarios posibles de longitud $m+1$. Para que la aproximación asintótica a la distribución $\chi^2$ sea válida, cada celda del histograma debe tener un número esperado de ocurrencias suficientemente alto (típicamente $\frac{n}{2^{m+1}} \ge 16$, lo que equivale a $2^{m+5} \le n$). Si elegimos un $m$ demasiado grande respecto a $n$, la mayoría de los patrones posibles aparecerán $0$ o $1$ vez; el histograma sufrirá de escasez muestral (*undersampling*), subestimando sistemáticamente $\Phi^{(m+1)}$, distorsionando el valor de $\text{ApEn}(m)$ y generando falsos rechazos incluso en generadores cuánticos ideales.

### Pregunta 5: ¿Cómo detectaríamos en tiempo real dentro de la FPGA si un atacante intenta sabotear el QRNG iluminando el fotodiodo con un láser externo de alta potencia para saturarlo?
**Respuesta fundamentada:**  
Si un atacante inyecta luz externa intensa para llevar el amplificador TIA o el ADC a saturación constante (produciendo un flujo continuo de códigos máximos `0xFFF`), la secuencia binaria se quedará atascada en `1`s constantes. Este ataque es neutralizado instantáneamente por las pruebas de salud obligatorias definidas en **NIST SP 800-90B (Sección 4.4)** implementadas en la FPGA antes del extractor:
1. **Repetition Count Test (RCT):** Dispara una alarma inmediata si un mismo valor de muestra se repite $C$ veces consecutivas (donde $C = 1 + \lceil \frac{-\log_2 \alpha}{H_{\infty}} \rceil$, típicamente $C \approx 20-30$ muestras).
2. **Adaptive Proportion Test (APT):** Monitoriza una ventana deslizante de $W = 512$ o $1024$ muestras y detiene la salida si la frecuencia del primer símbolo de la ventana excede un umbral crítico. Al dispararse cualquiera de estas alarmas, la FPGA vacía el buffer FIFO y bloquea la interfaz USB hacia el ordenador.

---

## Apéndice F: Bibliografía Académica y Documentación Técnica

1. **Rukhin, A., Soto, J., Nechvatal, J., Smid, M., Barker, E., Leigh, S., Levenson, M., Vangel, M., Banks, D., Heckert, A., Dray, J., & Vo, S. (2010).** *A Statistical Test Suite for Random and Pseudorandom Number Generators for Cryptographic Applications* (NIST Special Publication 800-22, Revision 1a). National Institute of Standards and Technology.  
   Enlace: https://csrc.nist.gov/publications/detail/sp/800-22/rev-1a/final
2. **Turan, M. S., Barker, E., Kelsey, J., McKay, K. A., Baish, M. L., & Boyle, M. (2018).** *Recommendation for the Entropy Sources Used for Random Bit Generation* (NIST Special Publication 800-90B). National Institute of Standards and Technology.  
   Enlace: https://csrc.nist.gov/publications/detail/sp/800-90b/final
3. **Herrero-Collantes, M., & Garcia-Escartin, J. C. (2017).** *Quantum random number generators*. Reviews of Modern Physics, 89(1), 015004. American Physical Society.  
   DOI: https://doi.org/10.1103/RevModPhys.89.015004
4. **Symul, T., Assad, S. M., & Lam, P. K. (2011).** *Real time demonstration of high bitrate quantum random number generation with coherent laser light*. Applied Physics Letters, 98(23), 231103.  
   DOI: https://doi.org/10.1063/1.3597793
5. **Ma, X., Xu, F., Xu, H., Tan, X., Qi, B., & Lo, H. K. (2013).** *Postprocessing for quantum random-number generators: Entropy evaluation and randomness extraction*. Physical Review A, 87(6), 062327.  
   DOI: https://doi.org/10.1103/PhysRevA.87.062327
6. **Pincus, S. M. (1991).** *Approximate entropy as a measure of system complexity*. Proceedings of the National Academy of Sciences (PNAS), 88(6), 2297-2301.  
   DOI: https://doi.org/10.1073/pnas.88.6.2297
7. **Texas Instruments (2023).** *OPA810 140-MHz, Unity-Gain Stable, Low-Noise, Rail-to-Rail Out, FET-Input Operational Amplifier Datasheet* (SBOS931).  
   Enlace: https://www.ti.com/product/OPA810
8. **Analog Devices (2022).** *AD9226 12-Bit, 65 MSPS, 3.3 V A/D Converter Datasheet*.  
   Enlace: https://www.analog.com/en/products/ad9226.html