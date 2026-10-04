return {
    requires = {"Transform Component", "Speed"},
    update = function(entity, dt) 
        local transform = entity:get_component("Transform Component")
        local speed = entity:get_component("Speed"):get("speed")
        local rotation = transform:get("rotation")
        transform:set("rotation", rotation + speed * dt)
    end
}