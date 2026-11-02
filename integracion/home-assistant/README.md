# Home Assistant

Configuración de ejemplo basada en **paquetes**: un archivo YAML por nodo con sus entidades MQTT.

| Archivo | Uso |
|---|---|
| `configuration.example.yaml` | Copiar como `configuration.yaml`; carga todos los paquetes de `packages/` |
| `secrets.example.yaml` | Copiar como `secrets.yaml` (ignorado por Git) |
| `packages/nodo_*.yaml` | Entidades de cada nodo según el contrato de tópicos |
| `automatizaciones-ejemplo.yaml` | Reglas de referencia; copiar como `ha-config/automations.yaml` y adaptar antes de activarlas |

## Adaptar al entorno

Los paquetes usan el entorno `vivienda`. Si su entorno es otro, reemplácelo en todos los tópicos, por ejemplo:

```bash
sed -i 's#vivienda/#restaurante/#g' ha-config/packages/*.yaml
```

Las entidades MQTT definidas en YAML requieren la integración MQTT configurada desde la interfaz. Cada entidad usa `availability_topic` para mostrar «no disponible» cuando el nodo cae.

## Evidencias sugeridas

Capturas del panel por entorno, historial de una variable, registro de una automatización ejecutada y la lista de entidades.

## Inicialización de automatizaciones

La configuración base incluye `automation: !include automations.yaml`. Durante
la instalación copie `automatizaciones-ejemplo.yaml` como
`ha-config/automations.yaml`, o cree ese archivo vacío si todavía no va a usar
automatizaciones. Los `entity_id` del ejemplo son ilustrativos: confirme que
existen en el servidor del equipo antes de activar las reglas.
