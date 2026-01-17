import esphome.codegen as cg
from esphome.components.light.effects import register_monochromatic_effect
from esphome.components.light.types import LightEffect
import esphome.config_validation as cv
from esphome.const import CONF_NAME, CONF_PORT

AUTO_LOAD = ["socket"]
DEPENDENCIES = ["network"]
CODEOWNERS = ["@tanishqmanuja"]

CONF_LUMINANCE_STRATEGY = "luminance_strategy"

ddp_ns = cg.esphome_ns.namespace("ddp")
DDPLightEffect = ddp_ns.class_("DDPLightEffect", LightEffect)

MonoLuminanceStrategy = ddp_ns.enum("MonoLuminanceStrategy")
MONO_LUMINANCE_STRATEGIES = {
    "max": MonoLuminanceStrategy.MAX,
    "average": MonoLuminanceStrategy.AVERAGE,
    "perceptual": MonoLuminanceStrategy.PERCEPTUAL,
}

CONFIG_SCHEMA = cv.All(cv.Schema({}), cv.only_with_arduino)

@register_monochromatic_effect(
    "ddp",
    DDPLightEffect,
    "DDP",
    {
        cv.Optional(CONF_PORT, default=4048): cv.port,
        cv.Optional(CONF_LUMINANCE_STRATEGY, default="perceptual"): cv.enum(
            MONO_LUMINANCE_STRATEGIES, lower=True
        ),
    },
)
async def ddp_light_effect_to_code(config, effect_id):
    effect = cg.new_Pvariable(effect_id, config[CONF_NAME])
    cg.add(effect.set_port(config[CONF_PORT]))
    cg.add(effect.set_luminance_strategy(config[CONF_LUMINANCE_STRATEGY]))
    return effect