#pragma once

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};
