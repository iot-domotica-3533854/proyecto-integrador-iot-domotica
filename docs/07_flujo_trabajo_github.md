# Flujo de trabajo en GitHub

Guía práctica para los equipos. Todos los comandos funcionan en Git Bash (Windows) o en la terminal de Ubuntu.

## 1. Preparación (una vez por integrante)

```bash
git config --global user.name  "Nombre Apellido"
git config --global user.email "correo-asociado-a-github@ejemplo.com"
git config --global init.defaultBranch main
git config --global pull.rebase false
```

Acepte la invitación al repositorio (correo o https://github.com/notifications) y clone:

```bash
git clone https://github.com/odorbes/proyecto-integrador-iot-domotica.git
cd proyecto-integrador-iot-domotica
```

Autenticación: GitHub no acepta la contraseña de la cuenta en la terminal. Use GitHub CLI (`gh auth login`), Git Credential Manager (incluido en Git para Windows) o un token personal.

## 2. Ciclo de trabajo de cada sesión

```bash
# 1. Actualizar main
git switch main
git pull

# 2. Crear rama para la tarea (enlazada a un Issue)
git switch -c equipo-01/nodo-01-lectura-dht11

# 3. Trabajar... luego revisar qué cambió
git status
python3 scripts/verificar_repositorio.py

# 4. Registrar cambios con mensaje descriptivo
git add nodos/nodo-01-ambiental
git commit -m "feat(nodo-01): lectura periodica de DHT11 con validacion de NaN"

# 5. Publicar la rama
git push -u origin equipo-01/nodo-01-lectura-dht11
```

Después abra el Pull Request en GitHub (botón «Compare & pull request»), complete la plantilla y escriba `Closes #N` para cerrar el Issue al integrar.

Si la rama ya existe y otro integrante subió cambios:

```bash
git switch equipo-01/nodo-01-lectura-dht11
git pull
```

Si `main` avanzó mientras trabajaba:

```bash
git switch main && git pull
git switch equipo-01/nodo-01-lectura-dht11
git merge main          # resolver conflictos si aparecen, luego git add + git commit
git push
```

## 3. Convención de ramas

| Patrón | Uso | Ejemplo |
|---|---|---|
| `equipo-XX/nodo-YY-<tema>` | Trabajo del especialista en su nodo | `equipo-02/nodo-02-maquina-estados` |
| `equipo-XX/replica-nodo-YY` | Réplica de un nodo por otro equipo | `equipo-04/replica-nodo-01` |
| `equipo-XX/servidor-<tema>` | Configuración del servidor del equipo | `equipo-03/servidor-mosquitto` |
| `equipo-XX/fase-N-<tema>` | Evidencias de fase | `equipo-05/fase-1-ficha-entorno` |
| `docente/<tema>` | Cambios en la estructura común | `docente/ajuste-rubrica` |

## 4. Issues, etiquetas e hitos

- Cada tarea planificada es un Issue (formulario «Tarea») con responsable, etiqueta de tipo, etiqueta de equipo, etiqueta de nodo y milestone de fase.
- Los fallos se registran con el formulario «Incidencia»: esperado, observado, diagnóstico y corrección. Son evidencia de diagnóstico para la rúbrica.
- La etiqueta `bloqueo` señala un impedimento que requiere atención docente.
- Recomendado: crear un tablero (GitHub Projects) con columnas «Por hacer», «En curso», «En revisión», «Hecho», filtrable por etiqueta de equipo.

## 5. Evidencias

- Guarde la evidencia junto al trabajo que demuestra: en `evidencias/` del nodo o en la carpeta de fase del equipo.
- Nombre: `AAAAMMDD_eqXX_nYY_hZ_descripcion.ext`, sin espacios ni tildes.
- Imágenes < 2 MB; vídeos ≤ 30 s y ≤ 10 MB o como enlace; logs en texto plano.
- Cada carpeta de evidencias tiene un `README.md` con una tabla índice: actualícela al agregar archivos.

## 6. Versiones aprobadas

Cuando el instructor aprueba un hito, crea un tag (por ejemplo `eq01-H2`, `n01-v1.0`). Los equipos receptores deben indicar en su réplica qué tag o commit del nodo reprodujeron:

```bash
git tag --list "n01-*"
git switch --detach n01-v1.0     # inspeccionar la versión transferida
git switch main                   # volver
```

## 7. Errores frecuentes

| Situación | Solución |
|---|---|
| `rejected ... fetch first` al hacer push | `git pull` en la rama, resolver conflictos, `git push` |
| Subí un archivo de secretos | No haga más commits encima; avise al instructor (ver `SECURITY.md`) y cambie la contraseña |
| Trabajé en `main` por error (sin commit) | `git switch -c equipo-XX/mi-rama` lleva los cambios a una rama nueva |
| Trabajé en `main` por error (con commit, sin push) | `git branch equipo-XX/mi-rama && git reset --hard origin/main && git switch equipo-XX/mi-rama` |
| Conflicto en un Markdown | Edite el archivo, conserve ambas partes cuando proceda, elimine las marcas `<<<<<<<`, `=======`, `>>>>>>>` |
| La verificación automática falla | Abra la pestaña «Checks» del PR, lea el error, corrija y haga push de nuevo |
