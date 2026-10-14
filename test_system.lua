return {
    requires = {"Velocity Component", "Speed"},
    update = function(entity, dt) 
        local velocity = entity:get_component("Velocity Component")
        local angularRotation, error = velocity:get("Angular Velocity")
	core:Log(error)
        local speed = entity:get_component("Speed"):get("speed")
        velocity:set("Angular Velocity", angularRotation + speed * dt)
    end
}