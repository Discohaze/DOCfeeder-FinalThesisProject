<?php

namespace App\Console;

use Illuminate\Console\Scheduling\Schedule;
use Illuminate\Foundation\Console\Kernel as ConsoleKernel;
use App\Console\Commands\MqttListener; // Add this

class Kernel extends ConsoleKernel
{
    /**
     * Define the application's command schedule.
     *
     * @param  \Illuminate\Console\Scheduling\Schedule  $schedule
     * @return void
     */
    protected function schedule(Schedule $schedule)
    {
        // Schedule feeding at 8 AM and 6 PM daily
        $schedule->command('feeding:scheduled')->twiceDaily(8, 18);
    }

    /**
     * Register the commands for the application.
     *
     * @return void
     */
    protected function commands()
    {
        $this->load(__DIR__.'/Commands');

        // ✅ Explicitly register MqttListener
        $this->commands([
            MqttListener::class,
        ]);

        require base_path('routes/console.php');
    }
}
