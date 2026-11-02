# Instalación del servidor en la Raspberry Pi 3

Procedimiento de referencia para **cada escenario/equipo**. Registre en
`equipos/equipo-XX/servidor/instalacion.md` las versiones reales, la IP reservada
y cualquier diferencia. No registre contraseñas, tokens ni claves.

## 1. Sistema operativo

1. Con Raspberry Pi Imager grabe **Raspberry Pi OS Lite (64-bit)** en la microSD.
2. En la personalización establezca hostname `rpi-eqXX`, usuario propio (no use
   `pi` con una clave por defecto), red y SSH habilitado.
3. Arranque y conecte: `ssh usuario@rpi-eqXX.local`.
4. Solicite en el router una reserva DHCP para la Raspberry Pi y registre la IP
   en la ficha privada de infraestructura del equipo.

```bash
sudo apt update && sudo apt full-upgrade -y
uname -m          # debe mostrar aarch64
```

## 2. Docker

```bash
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
sudo usermod -aG docker "$USER"
# Cierre la sesión SSH y vuelva a entrar.
docker version
docker compose version
```

## 3. Obtener y preparar los archivos

Ejecute desde el directorio personal del usuario:

```bash
git clone https://github.com/odorbes/proyecto-integrador-iot-domotica.git
mkdir -p ~/servidor
cp -r ~/proyecto-integrador-iot-domotica/integracion/docker/. ~/servidor/
cd ~/servidor
cp .env.example .env
mkdir -p ha-config/packages mosquitto/config mosquitto/data mosquitto/log
```

Edite `.env` únicamente si necesita cambiar la zona horaria. El archivo `.env`
no debe versionarse.

## 4. Crear las credenciales del broker ANTES de iniciar Mosquitto

El archivo `mosquitto/config/mosquitto.conf` exige `passwd` y deshabilita el
acceso anónimo. Por eso **no ejecute todavía** `docker compose up`.

Cree el archivo con la utilidad de la imagen oficial de Mosquitto. El comando
solicita la contraseña de forma interactiva; no la escriba como argumento:

```bash
docker run --rm -it --user 0:0 \
  -v "$PWD/mosquitto/config:/mosquitto/config" \
  eclipse-mosquitto:2 \
  mosquitto_passwd -c /mosquitto/config/passwd nodos
sudo chown 1883:1883 mosquitto/config/passwd
sudo chmod 640 mosquitto/config/passwd
```

El usuario `nodos` es el usuario MQTT de referencia. Use la misma credencial
en los nodos y en la integración MQTT de Home Assistant. No reutilice claves
personales ni publique el archivo `passwd`.

## 5. Preparar Home Assistant

```bash
cp ~/proyecto-integrador-iot-domotica/integracion/home-assistant/configuration.example.yaml \
   ha-config/configuration.yaml
cp ~/proyecto-integrador-iot-domotica/integracion/home-assistant/secrets.example.yaml \
   ha-config/secrets.yaml
cp ~/proyecto-integrador-iot-domotica/integracion/home-assistant/automatizaciones-ejemplo.yaml \
   ha-config/automations.yaml
cp ~/proyecto-integrador-iot-domotica/integracion/home-assistant/packages/*.yaml \
   ha-config/packages/
```

`secrets.yaml` contiene valores de ejemplo: sustitúyalos localmente y nunca lo
suba a Git. Revise `automations.yaml` y adapte los `entity_id`, umbrales y
acciones a las entidades que realmente existan en el escenario. Si aún no
corresponden, deje las automatizaciones de ejemplo sin activar o elimínelas;
no suponga que los nombres de entidad son universales.

## 6. Iniciar los servicios

Cuando existan `mosquitto/config/passwd`, `.env` y los archivos de configuración
de Home Assistant:

```bash
docker compose config
docker compose up -d
docker compose ps
docker compose logs --tail=50 mosquitto
docker compose logs --tail=50 homeassistant
```

Si Mosquitto no inicia, revise primero la existencia, propietario y permisos de
`mosquitto/config/passwd`, y después los registros del contenedor.

## 7. Configurar Home Assistant y MQTT

1. Abra `http://IP-DE-LA-RASPBERRY:8123` y cree el usuario administrador.
2. En **Ajustes → Dispositivos y servicios**, añada la integración **MQTT**.
3. Como broker use `127.0.0.1`, puerto `1883`, usuario `nodos` y la contraseña
   creada en el paso 4. Home Assistant usa `network_mode: host`, por lo que
   `127.0.0.1` apunta al host Raspberry Pi.
4. Reinicie Home Assistant y verifique las entidades de los paquetes.
5. Adapte el entorno `vivienda` de los tópicos al escenario real, si corresponde,
   siguiendo `integracion/home-assistant/README.md`.

## 8. Verificación (evidencias H4 y H5)

- [ ] `docker compose ps` muestra ambos servicios en ejecución.
- [ ] Los registros de Mosquitto no muestran errores de autenticación o lectura
      del archivo `passwd`.
- [ ] Cada nodo publica su tópico de disponibilidad y aparece `online`.
- [ ] Home Assistant muestra entidades de los cinco nodos del equipo.
- [ ] Se puede observar telemetría y ejecutar únicamente órdenes seguras de
      prueba sobre actuadores de baja tensión.
- [ ] Tras reiniciar la Raspberry Pi, los servicios vuelven a iniciar.
- [ ] La configuración versionada no contiene secretos.

## 9. Respaldo

```bash
cd ~/servidor
tar czf respaldo_$(date +%Y%m%d).tgz ha-config mosquitto/config --exclude='*.db'
```

El respaldo puede contener `secrets.yaml` y `passwd`: guárdelo fuera del
repositorio, con acceso restringido y protegido. No lo adjunte a Issues ni a
Pull Requests.
