mymod.api.echo("Hello from Lua!", 1)
mymod.api.echo("Hello from Lua!", 2)
mymod.api.echo("Hello from Lua!", (-1000000000000000 + 1) >> 62)

-- Try commenting out one of these to trigger an error
--mymod.api.echo("Hello from Lua!", "not a number")
--mymod.api.echo("Hello from Lua!")

mymod.api.echo("Last Hello from Lua!", 3*23) -- this is never printed if errors above
