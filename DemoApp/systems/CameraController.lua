return {
    requires = {"Speed", "Transform Component", "Camera Component"},
    update = function(entity, dt)
        local trans = entity:get_component("Transform Component")
        local position = trans:get("position")
        local speed = entity:get_component("Speed"):get("speed")
        if Input.IsActionHeld("Left") then
            position.x = position.x + speed * dt
        elseif Input.IsActionHeld("Right") then
            position.x = position.x - speed * dt
        end
        trans:set("position", position)
    end
}