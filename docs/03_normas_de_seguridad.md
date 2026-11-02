# Normas de seguridad, privacidad y límites de uso

Estas normas son obligatorias. Su incumplimiento detiene la actividad hasta que el instructor revise el montaje.

## Seguridad eléctrica

- Desenergizar antes de modificar el cableado; comprobar polaridad, tensión, corriente nominal y conexiones antes de alimentar.
- No conectar electroválvulas, sirenas, relés de potencia ni otras cargas directamente a GPIO. Usar una etapa de potencia dimensionada y protección para cargas inductivas (por ejemplo, diodo de rueda libre en cargas de corriente continua).
- Verificar el modelo exacto del SCT013 y si su salida es de corriente o de tensión. El acondicionamiento y la protección del ADC deben corresponder al modelo y a la tarjeta. No trabajar con conductores de red expuestos.
- Priorizar cargas de baja tensión. Toda prueba con tensión de red requiere autorización, supervisión del instructor y montaje protegido. El aprendiz no improvisa conexiones de red.
- Verificar límites de GPIO, niveles lógicos y ADC de la tarjeta específica. No asumir que todas las placas toleran 5 V.
- Dimensionar fuentes de 12 V para electroválvula y sirena; no alimentarlas desde el regulador de la tarjeta.
- Probar sirenas avisando al grupo y evitando exposición auditiva innecesaria.
- Controlar el agua del circuito de riego: recipiente, bandeja y distancia segura respecto a la electrónica.

## Seguridad informática

- Credenciales únicas y robustas por equipo y por servicio; Mosquitto sin acceso anónimo.
- Red local controlada; no exponer Home Assistant, Mosquitto, SSH ni la cámara a Internet.
- Secretos solo en archivos locales ignorados por Git (`secrets.h`, `secrets.yaml`, `.env`, `passwd`).
- Los UID RFID son identificadores técnicos, no credenciales criptográficas.
- Actualizar el sistema de la Raspberry Pi y las imágenes de contenedor de forma planificada, con respaldo previo.

## Privacidad

- Considerar privacidad y consentimiento al captar vídeo. No publicar imágenes de personas sin su consentimiento.
- No asociar UID de tags a nombres reales en el repositorio; usar alias («tag_prueba_A»).
- No subir capturas que muestren contraseñas, tokens o direcciones con credenciales.

## Límites de uso

El control de acceso, las alarmas y la automatización son prototipos educativos, no sistemas certificados. No se utilizan para proteger personas, instalaciones críticas ni para decisiones clínicas. En el entorno hospitalario todo es simulación educativa.

## Lista de verificación antes de energizar

- [ ] Esquema revisado contra la ficha técnica (tensión, corriente, pinout).
- [ ] Fuentes con tensión y corriente adecuadas; masas comunes donde corresponde.
- [ ] Cargas inductivas con protección; actuadores con estado seguro por defecto.
- [ ] Ningún conductor de red expuesto; montaje firme.
- [ ] Instructor informado si hay tensión de red, agua o sirena.
