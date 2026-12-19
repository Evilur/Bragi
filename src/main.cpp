#include "base/format.h"

#include <exception>
#include <numbers>

static inline void on_terminate() noexcept;

int main() {
    /* Bind the 'on_terminate' handler */
    std::set_terminate(on_terminate);

    char buffer[1024];

    base::snprintf<
        "\033[32mString: {:*>8}\n"
        "Integer: {:+08d}\n"
        "Hexadecimal: {:#010x}\n"
        "Floating point: {:10.2f}\n"
        "String precision: {:.5s}\n"
        "Character: {:>4c}\n"
        "Boolean: {}"
    >(
        buffer, sizeof(buffer),
        "cat", 42, 48879u, std::numbers::pi, "Hello, world!", 'Z', true
    );
    puts(buffer);

    base::snprintf<
        "\033[33mLeft:   [{:<8}]\n"
        "Right:  [{:>8}]\n"
        "Center: [{:^8}]\n"
        "Fill:   [{:*^8}]"
    >(
        buffer, sizeof(buffer),
        "cat", "cat", "cat", "cat"
    );
    puts(buffer);

    base::snprintf<
        "\033[34mDefault:  {}\n"
        "Plus:     {:+d}\n"
        "Space:    {: d}\n"
        "Negative: {:+d}"
    >(
        buffer, sizeof(buffer),
        42, 42, 42, -42
    );
    puts(buffer);

    base::snprintf<
        "\033[35mDecimal:     {:d}\n"
        "Binary:      {:#b}\n"
        "Octal:       {:#o}\n"
        "Hex lower:   {:#x}\n"
        "Hex upper:   {:#X}"
    >(
        buffer, sizeof(buffer),
        255, 255, 255, 48879u, 48879u
    );
    puts(buffer);

    base::snprintf<
        "\033[36mFloat 1: {:.2f}\n"
        "Float 2: {:.4f}\n"
        "Float 3: {:.0f}\n"
        "String 1: {:.3s}\n"
        "String 2: {:.8s}"
    >(
        buffer, sizeof(buffer),
        3.1415926, 3.1415926, 3.1415926, "Hello world!", "Hello world!"
    );
    puts(buffer);

    base::snprintf<
        "\033[32mDynamic width: {:>{}}\n"
        "Dynamic precision: {:.{}f}\n"
        "Both: {:{}.{}f}"
    >(
        buffer, sizeof(buffer),
        42, 8,
        3.1415926, 3,
        3.1415926, 10, 4
    );
    puts(buffer);

    return 0;
#if 0
    HttpClient client("google.com", "/", "GET");
    client.Flush();

    const HttpResponse& response = client.Response();
    if (!response.IsValid()) {
        INFO_LOG("The response is not valid");
        return 0;
    }

    INFO_LOG("Status code: %hu", response.StatusCode());
    if (response.IsChunkedEncoding())
        INFO_LOG("Transfer-Encoding: chunked");
    else if (const Nullable<uint64_t> content_length =
             response.ContentLength(); content_length != nullptr)
        INFO_LOG("Content-Length: %lu", *content_length);

    char penis[2048];
    const size_t sz = client.Read(penis, sizeof(penis));
    INFO_LOG("Read %lu bytes from the client", sz);
    (void)fwrite("\033[0m", 1, sizeof("\033[0m") - 1, stdout);
    (void)fwrite(penis, 1, sz, stdout);
    (void)fflush(stdout);

    return 0;

    /* Create a bot cluster */
    dpp::cluster bot = dpp::cluster(Properties::BotToken());

    /* Create event handlers */
    bot.on_slashcommand(on_slashcommand);
    bot.on_voice_state_update(on_voice_state_update);
    bot.on_voice_ready(on_voice_ready);
    bot.on_voice_track_marker(on_voice_track_marker);
    bot.on_ready(on_ready);

    /* Start the bot */
    INFO_LOG("Starting the bot");
    bot.start(dpp::st_wait);
#endif
}

static void on_terminate() noexcept {
    /* Get the current exception */
    const std::exception_ptr exception = std::current_exception();

    /* If there is no current exceptions */
    if (!exception)
        FATAL_LOG("Terminate called without an active exception");

    /* Print the exception message */
    try {
        std::rethrow_exception(exception);
    } catch (const std::exception& e) {
        FATAL_LOG("Unhandled exception of type '%s':\n%s",
                  typeid(e).name(), e.what());
    } catch (...) { FATAL_LOG("Unhandled unknown exception"); }
}

#if 0
void on_slashcommand(const dpp::slashcommand_t &event) {
    /* Get a command name */
    const std::string command_name = event.command.get_command_name();

    /* Get the bragi instance */
    ServerCore *const bragi = ServerCore::Get(event.command.guild_id);

    try {
        /* Run a command and get a result _message */
        const dpp::message message =
            command_name == "play" ? bragi->PlayCommand(event) :
            command_name == "skip" ? bragi->SkipCommand(event) :
            command_name == "list" ? bragi->ListCommand() :
            command_name == "next" ? bragi->NextCommand(event) :
            command_name == "loop" ? bragi->LoopCommand(event) :
            command_name == "remove" ? bragi->RemoveCommand(event) :
            command_name == "join" ? bragi->JoinCommand(event) :
            command_name == "speed" ? bragi->SpeedCommand(event) :
            command_name == "leave" ? bragi->LeaveCommand(event) :
            command_name == "ping" ? ServerCore::PingCommand(event) :
            throw BragiException(_("**Unexpected error**"),
                                 BragiException::MAJOR);
        event.reply(message);
    } catch (const BragiException& e) {
        /* Handle the exception and print the error message to the user */
        const dpp::message& message = e.GetMessage();
        event.reply(message);
    }
}

void on_voice_state_update(const dpp::voice_state_update_t &event) {
    ServerCore::Get(event.state.guild_id)->OnVoiceStateUpdate(event);
}

void on_voice_ready(const dpp::voice_ready_t &event) {
    ServerCore::Get(event.voice_client->server_id)->OnVoiceReady(event);
}

void on_voice_track_marker(const dpp::voice_track_marker_t &event) {
    ServerCore::Get(event.voice_client->server_id)->OnMarker();
}

void on_ready(const dpp::ready_t &event) {
    dpp::cluster *bot = event.owner;

    /* Add slash commands */
    bot->global_command_create(
        dpp::slashcommand("ping", DIC_SLASH_PING, bot->me.id));

    bot->global_command_create(
        dpp::slashcommand("join", DIC_SLASH_JOIN, bot->me.id).add_option(
            dpp::command_option(dpp::co_user, "user", DIC_SLASH_JOIN_USER,
                                false)));

    bot->global_command_create(
        dpp::slashcommand("leave", DIC_SLASH_LEAVE, bot->me.id));

    bot->global_command_create(
        dpp::slashcommand("play", DIC_SLASH_PLAY, bot->me.id).add_option(
            dpp::command_option(dpp::co_string, "query", DIC_SLASH_PLAY_QUERY,
                                true)));

    bot->global_command_create(
        dpp::slashcommand("skip", DIC_SLASH_SKIP, bot->me.id).add_option(
            dpp::command_option(dpp::co_integer, "number",
                                DIC_SLASH_SKIP_NUMBER, false)));

    bot->global_command_create(
        dpp::slashcommand("remove",
                          _("Remove track(s) from the playlist"),
                          bot->me.id)
            .add_option(dpp::command_option(
                dpp::co_string,
                "removable",
                _("Which track(s) should be removed"),
                false
            ))
    );

    bot->global_command_create(
        dpp::slashcommand("speed", DIC_SLASH_SPEED, bot->me.id).add_option(
            dpp::command_option(dpp::co_integer, "percent",
                                DIC_SLASH_SPEED_PERCENT, false)));

    bot->global_command_create(
        dpp::slashcommand("next", DIC_SLASH_NEXT, bot->me.id).add_option(
            dpp::command_option(dpp::co_integer, "number",
                                DIC_SLASH_NEXT_ORDINAL, false)));

    bot->global_command_create(
        dpp::slashcommand("loop", DIC_SLASH_LOOP, bot->me.id).add_option(
            dpp::command_option(dpp::co_string, "type", DIC_SLASH_LOOP_TYPE,
                                false).add_choice(
                dpp::command_option_choice("Disabled", "d")).add_choice(
                dpp::command_option_choice("Track", "t")).add_choice(
                dpp::command_option_choice("Playlist", "p"))));

    bot->global_command_create(
        dpp::slashcommand("list", DIC_SLASH_LIST, bot->me.id));

    INFO_LOG("Bot is ready");
}
#endif
