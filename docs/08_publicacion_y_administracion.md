# Publicación y administración del repositorio (instructor)

## 1. Requisitos

- Cuenta de GitHub del instructor o una organización institucional.
- Git instalado: https://git-scm.com/downloads
- GitHub CLI (`gh`) recomendado: https://cli.github.com

## 2. Decisión de visibilidad y preparación

**Publicar inicialmente como repositorio privado.** El proyecto contiene
configuraciones de infraestructura, evidencias y documentación de escenarios.
La visibilidad privada reduce la exposición accidental, pero no reemplaza la
prohibición de subir credenciales, datos personales, claves Wi-Fi, archivos
`passwd`, `secrets.yaml` ni configuraciones sensibles.

Antes de publicar:

1. Complete la asignación de escenarios, integrantes y usuarios GitHub en
   `equipos/README.md`.
2. Confirme que los cinco equipos disponen de un escenario y una Raspberry Pi 3
   independiente, con acceso de red y recursos inventariados.
3. Complete o confirme las fechas de H1–H6 en `docs/02_cronograma_y_hitos.md`.
4. Sustituya `TU-USUARIO` en los enlaces y comandos por el usuario u organización
   real. Revise también `.github/ISSUE_TEMPLATE/config.yml`.
5. Ejecute `python3 scripts/verificar_repositorio.py` y revise manualmente que
   no haya credenciales, direcciones privadas innecesarias ni datos personales.

## 3. Publicar la estructura

Descomprima el ZIP y abra una terminal dentro de
`proyecto-integrador-iot-domotica`.

### Opción A — Con GitHub CLI

```bash
gh auth login
git init
git branch -M main
git add .
git status
# Revise el listado antes de confirmar.
git commit -m "feat: estructura inicial del proyecto integrador IoT"
gh repo create proyecto-integrador-iot-domotica --private --source=. --remote=origin --push \
  --description "Proyecto integrador IoT y domótica: cinco nodos ESP32, MQTT, Raspberry Pi 3 y Home Assistant. Guías, evidencias por fase y transferencia entre equipos."
gh repo edit --add-topic iot,domotica,esp32,mqtt,home-assistant,raspberry-pi,educacion
bash scripts/configurar_github.sh
```

No cambie a `--public` durante la puesta en marcha. Cualquier publicación abierta
posterior debe ser una decisión institucional y una revisión separada de
propiedad intelectual, datos, imágenes y seguridad.

### Opción B — Con la interfaz web

1. En GitHub seleccione **New repository**, nombre
   `proyecto-integrador-iot-domotica`, visibilidad **Private**, sin README, sin
   licencia y sin `.gitignore` (ya están en la copia local).
2. En la terminal:

```bash
git init
git branch -M main
git add .
git status
git commit -m "feat: estructura inicial del proyecto integrador IoT"
git remote add origin https://github.com/odorbes/proyecto-integrador-iot-domotica.git
git push -u origin main
```

3. Ejecute `bash scripts/configurar_github.sh` (requiere `gh`) o cree las etiquetas
   e hitos manualmente según `.github/labels.yml` y
   `docs/02_cronograma_y_hitos.md`.

## 4. Permisos

| Actor | Permiso recomendado |
|---|---|
| Instructor | Admin |
| Integrantes de equipos | Write, con revisión obligatoria antes de integrar a `main` |
| Observadores | Read |

Invite únicamente las cuentas verificadas de los aprendices. En un repositorio
individual, GitHub permite administrar colaboradores; en una organización,
cree equipos (`equipo-01`…`equipo-05`) y asigne permisos según la política
institucional. No publique listas de correos o datos personales en archivos
versionados.

## 5. Proteger la rama `main`

En **Settings → Rules → Rulesets** (o la sección equivalente de protección de
ramas):

- Target: `main`.
- Require a pull request before merging, con al menos una aprobación.
- Require status checks to pass: `verificar` (después de la primera ejecución
  satisfactoria del workflow).
- Bloquear force pushes y eliminación de la rama.
- Activar revisión de Code Owners si la configuración institucional lo permite.

La disponibilidad de algunas reglas para repositorios privados depende del
plan y del tipo de cuenta. Si una regla no está disponible, aplique el control
operativo equivalente: ningún aprendiz integra directamente a `main`; el
instructor revisa y acepta los Pull Requests.

## 6. Seguimiento docente

- **Insights → Contributors** y **Pulse**: actividad del repositorio.
- **Milestones**: avance por fase.
- Filtrar Issues por equipo e hito.
- `evaluacion/matriz-seguimiento.md`: tablero consolidado que el instructor
  actualiza tras cada revisión.

## 7. Cierre y eventual publicación abierta

Al finalizar, revise el historial y el contenido completo, no solo la última
versión. Elimine del historial mediante un procedimiento específico cualquier
secreto que se hubiera comprometido (rotando primero la credencial afectada).
La conversión a público requiere autorización institucional y una auditoría
adicional de licencias, imágenes, datos personales y seguridad.
