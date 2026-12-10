#include "codexion.h"

void log_state(t_table *table, t_coder *coder, const char *message)
{
    t_time_us now;
    long long timestamp_ms;

    now = get_time();
    timestamp_ms = (long long)((now - table->start_time) / 1000);

    safe_mutex_handle(&table->log_mutex, LOCK);
    if (!table->end_simulation)
        printf("%lld %d %s\n", timestamp_ms, coder->id, message);
    safe_mutex_handle(&table->log_mutex, UNLOCK);
}