#include <cstdio>

extern "C" {
// For some reason the Lua headers don't properly wrap the
// declarations in extern "C" when included in a C++ mode,
// so we have to do it ourselves.
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}

namespace {
int api_echo(lua_State *L)
{
    const int nargs = lua_gettop(L);
    if (nargs != 2) {
        return luaL_error(L, "expected exactly 2 arguments, got %d", nargs);
    }

    luaL_checktype(L, 1, LUA_TSTRING);
    luaL_checkinteger(L, 2);

    const char *message = lua_tostring(L, 1);
    const lua_Integer num = lua_tointeger(L, 2);

    std::printf("[%s] (%lld) %s\n",
                __FUNCTION__,
                static_cast<long long>(num),
                message);
    return 0;
}
}

int main(void)
{
    std::printf(">>> Using release %s\n", LUA_RELEASE);

    lua_State *L = luaL_newstate();

    if (L == NULL) {
        std::fprintf(stderr, "Could not create Lua state\n");
        return 1;
    }

    luaL_openlibs(L);

    lua_newtable(L); /* mymod */
    lua_newtable(L); /* mymod.api */
    lua_pushcfunction(L, api_echo);
    lua_setfield(L, -2, "echo");
    lua_setfield(L, -2, "api");
    lua_setglobal(L, "mymod");

    if (luaL_dofile(L, "init.lua") != LUA_OK) {
        std::fprintf(stderr, "Lua error: %s\n", lua_tostring(L, -1));
        lua_close(L);
        return 1;
    }

    lua_close(L);
    return 0;
}
