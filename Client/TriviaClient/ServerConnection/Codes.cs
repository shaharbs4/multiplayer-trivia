using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal enum CODES
    {
        //responses
        LOGIN_RESPONSE = 1,
        SIGNUP_RESPONSE,
        ERROR_RESPONSE,
        LOGOUT_RESPONSE,
        GET_ROOMS_RESPONSE,
        GET_PLAYERS_IN_ROOM_RESPONSE,
        JOIN_ROOM_RESPONSE,
        CREATE_ROOM_RESPONSE,
        HIGH_SCORE_RESPONSE,
        GET_PERSONAL_STATS_RESPONSE,
        CLOSE_ROOM_RESPONSE,
        START_GAME_RESPONSE,
        GET_ROOM_STATE_RESPONSE,
        LEAVE_ROOM_RESPONSE,
        LEAVE_GAME_RESPONSE,
        GET_QUESTION_RESPONSE,
        SUBMIT_ANSWER_RESPONSE,
        GET_GAME_RESULTS_RESPONSE,
        ADD_QUESTION_RESPONSE,

        //requests
        SIGNUP_REQUEST = 100,
        LOGIN_REQUEST,
        HIGH_SCORE_REQUEST,
        LOGOUT_REQUEST,
        GET_ROOMS_REQUEST,
        GET_PLAYERS_IN_ROOM_REQUEST,
        GET_PERSONAL_STATS_REQUEST,
        JOIN_ROOM_REQUEST,
        CREATE_ROOM_REQUEST,
        CLOSE_ROOM_REQUEST,
        START_GAME_REQUEST,
        GET_ROOM_STATE_REQUEST,
        LEAVE_ROOM_REQUEST,
        LEAVE_GAME_REQUEST,
        GET_QUESTION_REQUEST,
        SUBMIT_ANSWER_REQUEST,
        GET_GAME_RESULTS_REQUEST,
        ADD_QUESTION_REQUEST
    }

    internal class Constants
    {
        public static readonly uint FAIL = 0;
        public static readonly uint SUCCESS = 1;
        public static readonly int PORT = 6767;
    }

}
