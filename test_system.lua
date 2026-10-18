return {
    requires = {"Velocity Component", "Speed"},
    update = function(entity, dt) 
        local velocity = entity:get_component("Velocity Component")
        local angularRotation = velocity:get("angularVelocity")
        local speed = entity:get_component("Speed"):get("speed")
        velocity:set("angularVelocity", angularRotation + speed * dt)
    end
}