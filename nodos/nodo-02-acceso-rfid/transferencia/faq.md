# Preguntas frecuentes · Nodo 2 · Control de acceso RFID

Base inicial a partir de la guía. El equipo especialista amplía esta lista con los problemas reales encontrados y su solución verificada; los receptores pueden proponer nuevas entradas por PR.

### El RC522 no lee ningún tag.

Verifique pines SPI, pin RST, alimentación del módulo y que el ejemplo de la biblioteca detecte la versión del firmware del lector.

### Las lecturas se repiten muchas veces.

Implemente un tiempo de bloqueo tras cada lectura y compare con el último UID leído.

### ¿Puedo usar el UID como contraseña?

No. Es un identificador técnico que puede copiarse; documente esta limitación.

### (Nueva pregunta)

Síntoma · causa verificada · solución · evidencia.
