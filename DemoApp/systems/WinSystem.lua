return {
    requires = {"Win Component"},
    update = function (entity, dt)
        if Input.IsActionPressed("Win") then
            core.LoadScene("Win Scene")
        end
    end
}