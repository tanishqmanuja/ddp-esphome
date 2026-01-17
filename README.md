# DDP ESPHome Component

Esphome external component for using DDP protocol as an effect in _monochromatic_ lights.

> ⚠️ This component is only available for _arduino_ framework only and does not have _esp-idf_ support.

## 📚 Usage

```yaml
external_components:
  - source: github://tanishqmanuja/ddp-esphome
    components: [ddp]
    refresh: always

ddp:

light:
  - platform: monochromatic
    # other stuff
    effects:
      - ddp
          port: 4048 # optional, defaults to 4048
          luminance_strategy: perceptual # optional, defaults to perceptual
```

Strategy options:

- `max`: use the maximum value of r, g, and b
- `average`: use the average of r, g, and b
- `perceptual`: better visual quality, uses 0.2126 r + 0.7152 g + 0.0722 b

## 🐨 Contributions

This project is open to contributions 😁

Please open an issue or pull request if you have any suggestions or find any bugs.

## 🍀 Show your Support

Give a ⭐️ if this project helped you or you find it interesting!
