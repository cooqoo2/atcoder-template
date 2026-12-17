// dump(n);              // 変数
// dump(n, m);           // 複数の変数
// dump(a);              // 一次元vector
// dump(dp);             // 二次元vector
// dump(dp[i]);          // 特定の行
// dump(q);              // queue
// dump(visited);        // vector<bool>
// dump_if(i == 5, dp);  // 条件付き出力

#pragma once

#ifndef ONLINE_JUDGE

#include <bits/stdc++.h>

// コンテナの最大表示要素数
#ifndef DUMP_LIMIT
#define DUMP_LIMIT 100
#endif

namespace cp_debug {

inline constexpr std::size_t limit = DUMP_LIMIT;

template<class T>
using bare = std::remove_cvref_t<T>;

template<class T>
concept Text = std::is_convertible_v<const T&, std::string_view>;

template<class T>
concept Range = std::ranges::range<const T> && !Text<T>;

template<class T>
concept Tuple = requires {
    typename std::tuple_size<bare<T>>::type;
};

template<class T>
struct is_optional : std::false_type {};

template<class T>
struct is_optional<std::optional<T>> : std::true_type {};

template<class T>
struct is_adapter : std::false_type {};

template<class T, class C>
struct is_adapter<std::queue<T, C>> : std::true_type {};

template<class T, class C>
struct is_adapter<std::stack<T, C>> : std::true_type {};

template<class T, class C, class Compare>
struct is_adapter<std::priority_queue<T, C, Compare>>
    : std::true_type {};

template<class T>
void write(std::ostream& out, const T& value);

template<class T>
void write(std::ostream& out, const T& value)
{
    using U = bare<T>;

    // bool・vector<bool>
    if constexpr (std::is_same_v<U, bool> ||
                  std::is_same_v<U, std::vector<bool>::reference>)
    {
        out << (static_cast<bool>(value) ? "true" : "false");
    }

    // char
    else if constexpr (std::is_same_v<U, char>)
    {
        out << '\'' << value << '\'';
    }

    // string
    else if constexpr (Text<T>)
    {
        if constexpr (std::is_pointer_v<U>)
        {
            if (value == nullptr)
            {
                out << "nullptr";
                return;
            }
        }

        out << std::quoted(std::string_view(value));
    }

    // optional
    else if constexpr (is_optional<U>::value)
    {
        if (value)
            write(out, *value);
        else
            out << "nullopt";
    }

    // queue・stack・priority_queue
    else if constexpr (is_adapter<U>::value)
    {
        // 元のコンテナを変更しないようにコピーする
        auto copy = value;

        if constexpr (requires { copy.top(); })
            out << "top -> ";
        else
            out << "front -> ";

        out << '[';

        std::size_t count = 0;

        while (!copy.empty() && count < limit)
        {
            if (count++)
                out << ", ";

            if constexpr (requires { copy.top(); })
                write(out, copy.top());
            else
                write(out, copy.front());

            copy.pop();
        }

        if (!copy.empty())
            out << (count ? ", ..." : "...");

        out << ']';
    }

    // vector・array・set・map・dequeなど
    else if constexpr (Range<T>)
    {
        out << '[';

        std::size_t count = 0;

        for (auto&& item : value)
        {
            if (count == limit)
            {
                out << (count ? ", ..." : "...");
                break;
            }

            if (count++)
                out << ", ";

            write(out, item);
        }

        out << ']';
    }

    // pair・tuple
    else if constexpr (Tuple<T>)
    {
        out << '(';

        std::size_t count = 0;

        std::apply([&](const auto&... items)
        {
            ((out << (count++ ? ", " : ""),
              write(out, items)), ...);
        }, value);

        out << ')';
    }

    // ll・int・double・bitsetなど
    else if constexpr (requires { out << value; })
    {
        out << value;
    }

    // AC Libraryのmodintなど
    else if constexpr (requires { out << value.val(); })
    {
        out << value.val();
    }

    // 未対応の型
    else
    {
        out << "<unsupported type>";
    }
}

// 二次元vector・グリッドなどを行単位で出力する
template<class T>
void write_top(std::ostream& out, const T& value)
{
    if constexpr (Range<T>)
    {
        using E = std::ranges::range_value_t<const T>;

        if constexpr (Range<E> || Text<E>)
        {
            if (std::ranges::empty(value))
            {
                out << "[]";
                return;
            }

            std::size_t row = 0;

            for (auto&& item : value)
            {
                if (row == limit)
                {
                    out << "\n  ...";
                    break;
                }

                out << "\n  [" << row++ << "] ";
                write(out, item);
            }
        }
        else
        {
            write(out, value);
        }
    }
    else
    {
        write(out, value);
    }
}

// 行番号・変数名・値を出力する
template<class... Ts>
void show(int line, const char* names, const Ts&... values)
{
    std::cerr << "[L" << line << "] " << names << " = ";

    if constexpr (sizeof...(Ts) == 1)
    {
        (write_top(std::cerr, values), ...);
    }
    else
    {
        std::size_t count = 0;

        ((std::cerr << (count++ ? " | " : ""),
          write(std::cerr, values)), ...);
    }

    std::cerr << '\n';
}

} // namespace cp_debug

// 通常のデバッグ出力
#define dump(...) \
    do { ::cp_debug::show(__LINE__, #__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__); } while (0)

// 条件付きデバッグ出力
#define dump_if(condition, ...) \
    do { if (condition) { dump(__VA_ARGS__); } } while (0)

#else

// AtCoder提出時はデバッグ出力を無効化
#define dump(...) ((void)0)
#define dump_if(...) ((void)0)

#endif