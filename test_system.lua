return {
    requires = {"Velocity Component", "Speed"},
    update = function(entity, dt) 
        local velocity = entity:get_component("Velocity Component")
        local linearVelocity = velocity:get("linearVelocity")
        local speed = entity:get_component("Speed"):get("speed")
        if Input.IsActionHeld("Forward") then
            linearVelocity.x = linearVelocity.x + speed * dt
	elseif Input.IsActionHeld("Back") then
	    linearVelocity.x = linearVelocity.x - speed * dt
        else 
            linearVelocity.x = 0
        end
        velocity:set("linearVelocity", linearVelocity)
    end
}