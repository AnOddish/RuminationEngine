return {
    requires = {"Velocity Component", "Speed", "Jumping Component"},
    fixed_update = function(entity, dt) 
        local velocity = entity:get_component("Velocity Component")
        local linearVelocity = velocity:get("linearVelocity")
        local speed = entity:get_component("Speed"):get("speed")

        local jumpSpeed = entity:get_component("Jumping Component"):get("jump speed")
        if Input.IsActionHeld("Left") then
            linearVelocity.x = linearVelocity.x - speed * dt
	    elseif Input.IsActionHeld("Right") then
	        linearVelocity.x = linearVelocity.x + speed * dt
        else 
            linearVelocity.x = 0
        end

        if (Input.IsActionPressed("Jump")) then
            linearVelocity.y = linearVelocity.y - jumpSpeed * dt
        end
        velocity:set("linearVelocity", linearVelocity)
    end
}