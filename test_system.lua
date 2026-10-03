return {
    requires = {"Transform Component"},
    update = function(entity, dt) 
        local transform = entity:get_component("Transform Component")
        local rotation = transform:get("rotation")
        transform:set("rotation", rotation + 1 * dt)
    end
}