return {
    requires = {"Transform Component"},
    update = function(entity, dt) 
        local transform = entity:get_transform()
        transform.Rotation = transform.Rotation + 0.1 * dt
    end
}