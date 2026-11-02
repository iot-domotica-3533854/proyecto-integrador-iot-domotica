# Lista de verificación del instructor — inicio del proyecto

**Fecha prevista de inicio:** 3 de noviembre de 2026.  
**Propósito:** confirmar que los cinco equipos pueden comenzar sin depender de
decisiones de infraestructura o administración pendientes.

## A. Asignación y organización

- [ ] Confirmar los cinco escenarios y su correspondencia con equipo-01 a equipo-05.
- [ ] Registrar integrantes y nombres de usuario GitHub en `equipos/README.md`.
- [ ] Confirmar el nodo especialista inicial de cada equipo.
- [ ] Confirmar que cada equipo tiene un responsable de coordinación y roles rotativos.
- [ ] Verificar que cada equipo tiene acceso únicamente a los recursos autorizados.

## B. Recursos y estaciones

- [ ] Verificar una Raspberry Pi 3 por escenario, con microSD y fuente funcional.
- [ ] Confirmar que cada Raspberry Pi tiene Raspberry Pi OS Lite de 64 bits.
- [ ] Confirmar conectividad LAN, reserva DHCP y acceso SSH.
- [ ] Verificar Docker Engine y Docker Compose.
- [ ] Inventariar ESP32, sensores, actuadores, fuentes, interfaces, cables y herramientas.
- [ ] Identificar los componentes compartidos y el mecanismo de préstamo/devolución.
- [ ] Verificar disponibilidad de instrumentos y elementos de protección.

## C. Servidores y seguridad

- [ ] Confirmar que Mosquitto y Home Assistant pueden iniciar en cada servidor.
- [ ] Crear credenciales MQTT individuales o de equipo y almacenarlas fuera de Git.
- [ ] Confirmar que `.env`, `passwd`, `secrets.yaml` y claves están excluidos del repositorio.
- [ ] Cambiar credenciales predeterminadas y no reutilizar contraseñas personales.
- [ ] No exponer SSH, MQTT ni Home Assistant directamente a Internet.
- [ ] Verificar respaldo inicial y procedimiento de recuperación.
- [ ] Confirmar que las pruebas de actuadores se realizan con baja tensión y límites seguros.

## D. Repositorio y colaboración

- [ ] Ejecutar `python3 scripts/verificar_repositorio.py` sin errores.
- [ ] Revisar manualmente `git status` antes del primer commit.
- [ ] Crear el repositorio GitHub como privado.
- [ ] Publicar la rama `main` y comprobar que el workflow de verificación termina correctamente.
- [ ] Crear etiquetas y milestones con `bash scripts/configurar_github.sh`.
- [ ] Invitar a los aprendices con sus cuentas correctas.
- [ ] Configurar revisión obligatoria de Pull Requests y proteger `main`.
- [ ] Comprobar que cada equipo puede clonar, crear una rama y abrir un Issue o PR de prueba.

## E. Inicio pedagógico

- [ ] Socializar el reto, los cinco nodos, los cinco escenarios y el resultado final esperado.
- [ ] Explicar la especialización inicial y la obligación de transferir y replicar.
- [ ] Revisar las seis fases, hitos, fechas y evidencias mínimas.
- [ ] Explicar criterios de evaluación y evaluación individual.
- [ ] Socializar riesgos eléctricos, mecánicos, de presión, agua, privacidad y seguridad digital.
- [ ] Dejar registrada el acta de inicio y las novedades en la bitácora del instructor.

## Decisión de inicio

- [ ] **Apto para iniciar:** todos los controles críticos de asignación, seguridad,
      conectividad, recursos y acceso al repositorio están verificados.
- [ ] **Inicio condicionado:** registrar cada pendiente, responsable y fecha de
      solución; no iniciar actividades que dependan del control pendiente.
- [ ] **No iniciar:** existe un riesgo de seguridad, falta un servidor/estación
      esencial o no están disponibles los recursos mínimos para trabajar.

**Nota:** no marque una casilla por expectativa. Marque únicamente después de
verificar el recurso, la configuración o la evidencia correspondiente.
