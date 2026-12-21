// STOCH factory presets (phase-1 set). Values are native parameter units; anything not
// listed starts from the parameter default. The core test-suite renders every preset.
#include "FactoryPresets.h"
#include "core/Params.h"

using namespace stoch;

const std::vector<FactoryPreset>& factoryPresets()
{
    static const std::vector<FactoryPreset> presets {
        { "Ivory Strings", "Lush Pads", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 5 }, { "s_unidetune", 0.3f }, { "s_unispread", 0.9f },
            { "s_ssdetune", 0.4f }, { "s_o2level", 0.4f }, { "s_cutoff", 3200 }, { "s_res", 0.18f }, { "s_fltenv", 0.15f },
            { "s_e1a", 0.8f }, { "s_e1r", 3.0f }, { "s_e2a", 1.2f }, { "s_e2r", 3.0f }, { "s_drift", 0.3f }, { "s_level", 0.55f },
            { "n2_on", 1 }, { "n2_level", 0.12f }, { "nenv_a", 1.0f }, { "nenv_r", 3.0f },
            { "ch_on", 1 }, { "ch_mode", 1 }, { "ch_mix", 0.35f },
            { "rv_algo", 1 }, { "rv_decay", 6.0f }, { "rv_mix", 0.35f }, { "s_l1_on", 1 }, { "s_l1_rate", 0.12f },
            { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Cutoff }, { "sm1_amt", 0.15f   }, { "m_output", 6.0f }, { "m_volume", -3.1f} } },

        { "Cathedral Breath", "Cinematic", {
            { "n2_on", 1 }, { "n2_level", 0.4f }, { "n2_send", 1.0f }, { "n1_on", 1 }, { "n1_level", 0.15f }, { "n1_send", 0.6f },
            { "nenv_a", 2.0f }, { "nenv_r", 5.0f }, { "c_on", 1 }, { "c_mode", 1 }, { "c_level", 0.9f }, { "sp_harm", 32 }, { "sp_tilt", -0.4f },
            { "sp_hspread", 0.35f }, { "sp_blur", 0.6f }, { "s_o1wave", 0 }, { "s_o2level", 0 }, { "s_level", 0.25f }, { "s_e1a", 2.0f }, { "s_e1r", 5.0f },
            { "rv_algo", 2 }, { "rv_decay", 12.0f }, { "rv_mix", 0.45f }, { "dl_on", 1 }, { "dl_mix", 0.15f }, { "dl_fb", 0.5f   }, { "m_output", 6.0f }, { "m_volume", -4.8f} } },

        { "Glass Resonance", "Metallic", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.3f }, { "n1_send", 1.0f }, { "n1_route", 4 },
            { "nenv_a", 0.001f }, { "nenv_d", 0.12f }, { "nenv_s", 0.0f }, { "nenv_r", 0.2f },
            { "c_on", 1 }, { "c_mode", 0 }, { "r_model", 1 }, { "r_decay", 3.0f }, { "r_excite", 0.6f }, { "r_gain", 0.7f }, { "r_density", 16 },
            { "rv_algo", 3 }, { "rv_decay", 2.5f }, { "rv_mix", 0.3f   }, { "m_output", -0.9f }, { "m_volume", -6.0f} } },

        { "Brown Earth Drone", "Drones", {
            { "s_on", 0 }, { "n3_on", 1 }, { "n3_level", 0.6f }, { "n3_envamt", 0.0f }, { "n3_send", 0.8f },
            { "n7_on", 1 }, { "n7_level", 0.12f }, { "n7_envamt", 0.0f }, { "n7_tune", -24 }, { "n7_modamt", 0.3f },
            { "c_on", 1 }, { "c_mode", 2 }, { "c_blend", 0.5f }, { "r_model", 4 }, { "r_decay", 6 }, { "sp_harm", 16 }, { "sp_tune", -12 },
            { "fa_cutoff", 1800 }, { "fa_res", 0.3f }, { "g_l1_on", 1 }, { "g_l1_rate", 0.05f },
            { "gm1_src", (float) GSrc::GLfo1 }, { "gm1_dst", (float) GDst::FACutoff }, { "gm1_amt", 0.3f },
            { "rv_algo", 2 }, { "rv_decay", 15 }, { "rv_mix", 0.4f   }, { "m_output", -6.8f }, { "m_volume", -6.0f} } },

        { "Particle Rain", "Textures", {
            { "s_on", 0 }, { "n6_on", 1 }, { "n6_level", 0.6f }, { "n6_density", 0.45f }, { "n6_width", 1.0f }, { "n6_color", -0.2f },
            { "n6_envamt", 0.4f }, { "n6_send", 0.4f }, { "c_on", 1 }, { "c_mode", 1 }, { "sp_morph", 0.6f }, { "sp_harm", 20 },
            { "gr_on", 1 }, { "gr_mix", 0.35f }, { "gr_pitch", 12 }, { "rv_decay", 5 }, { "rv_mix", 0.35f   }, { "m_output", 6.0f }, { "m_volume", 3.6f} } },

        { "Lorenz Machine", "Sci-Fi", {
            { "s_on", 0 }, { "n7_on", 1 }, { "n7_level", 0.5f }, { "n7_color", 0.5f }, { "n7_modamt", 0.4f }, { "n7_modrate", 0.1f },
            { "fa_type", 5 }, { "fa_cutoff", 900 }, { "fa_res", 0.55f }, { "fa_modamt", 0.4f }, { "fa_modrate", 0.2f },
            { "ph_on", 1 }, { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.3f }, { "rv_mix", 0.25f   }, { "m_output", 6.0f }, { "m_volume", 4.0f} } },

        { "Bit Storm", "Digital", {
            { "s_on", 0 }, { "n8_on", 1 }, { "n8_level", 0.5f }, { "n8_density", 0.6f }, { "n8_color", 0.3f }, { "n8_modamt", 0.6f },
            { "nenv_d", 0.3f }, { "nenv_s", 0.4f }, { "sa_on", 1 }, { "sa_mode", 5 }, { "sa_drive", 0.35f },
            { "dl_on", 1 }, { "dl_algo", 2 }, { "dl_divl", 4 }, { "dl_divr", 3 }, { "dl_mix", 0.25f   }, { "m_output", 0.9f }, { "m_volume", -6.0f} } },

        { "Ladder Bass", "Bass", {
            { "s_voicemode", 2 }, { "s_o1wave", 2 }, { "s_o2wave", 3 }, { "s_o2coarse", -12 }, { "s_o2fine", 0 }, { "s_o2level", 0.5f },
            { "s_sub", 0.5f }, { "s_cutoff", 380 }, { "s_res", 0.35f }, { "s_fltenv", 0.45f }, { "s_e2d", 0.25f }, { "s_e2s", 0.1f },
            { "s_e1d", 0.4f }, { "s_e1s", 0.7f }, { "s_e1r", 0.12f }, { "s_glideon", 1 }, { "s_glidetime", 0.06f }, { "s_glidelegato", 1 },
            { "s_drive", 0.3f }, { "rv_on", 0   }, { "m_output", 0.7f }, { "m_volume", -6.0f} } },

        { "Brass Lead", "Analog", {
            { "s_voicemode", 1 }, { "s_o1wave", 2 }, { "s_o2wave", 2 }, { "s_o2fine", 9 }, { "s_o2level", 0.7f },
            { "s_cutoff", 1500 }, { "s_fltenv", 0.4f }, { "s_e2a", 0.06f }, { "s_e2d", 0.6f }, { "s_e2s", 0.4f },
            { "s_glideon", 1 }, { "s_glidetime", 0.08f }, { "s_drift", 0.25f }, { "ch_on", 1 }, { "dl_on", 1 }, { "dl_mix", 0.18f },
            { "s_l1_on", 1 }, { "s_l1_rate", 5.5f }, { "s_l1_delay", 0.4f }, { "s_l1_fade", 0.6f },
            { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Pitch }, { "sm1_amt", 0.008f },
            { "sm2_src", (float) SSrc::ModWheel }, { "sm2_dst", (float) SDst::Cutoff }, { "sm2_amt", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -4.6f} } },

        { "Metal Hat Kit", "Percussion", {
            { "s_on", 0 }, { "n5_on", 1 }, { "n5_level", 0.55f }, { "n5_color", 0.45f }, { "n5_density", 0.8f },
            { "n1_on", 1 }, { "n1_level", 0.2f }, { "n1_color", 0.6f },
            { "nenv_a", 0.001f }, { "nenv_d", 0.08f }, { "nenv_s", 0.0f }, { "nenv_r", 0.09f },
            { "fb_on", 1 }, { "fb_type", 1 }, { "fb_cutoff", 3000 }, { "rv_algo", 0 }, { "rv_decay", 0.8f }, { "rv_mix", 0.15f   }, { "m_output", 6.0f }, { "m_volume", -1.5f} } },

        { "Pulse Chords", "Sequences", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 4 }, { "s_cutoff", 2600 }, { "s_e1r", 0.8f },
            { "pu_on", 1 }, { "pu_mode", 3 }, { "pu_wave", 5 }, { "pu_div", 4 }, { "pu_depth", 0.9f }, { "pu_gate", 0.45f }, { "pu_swing", 0.2f },
            { "dl_on", 1 }, { "dl_mix", 0.2f }, { "rv_mix", 0.25f   }, { "m_output", 6.0f }, { "m_volume", -4.2f} } },

        { "Crystal Arp", "Sequences", {
            { "ar_on", 1 }, { "ar_mode", 2 }, { "ar_oct", 2 }, { "ar_div", 4 }, { "ar_gate", 0.5f },
            { "s_o1wave", 5 }, { "s_wtbank", 3 }, { "s_wtpos", 0.6f }, { "s_o2level", 0.0f },
            { "s_e1a", 0.001f }, { "s_e1d", 0.35f }, { "s_e1s", 0.0f }, { "s_e1r", 0.4f }, { "s_cutoff", 9000 },
            { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.3f }, { "rv_decay", 4 }, { "rv_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", 0.0f} } },

        { "Infinite Field", "Evolving", {
            { "itx_on", 1 }, { "itx_amount", 0.8f }, { "itx_evolve", 0.6f },
            { "s_oscmode", 1 }, { "s_wtbank", 5 }, { "s_evolve", 0.6f }, { "s_e1a", 1.5f }, { "s_e1r", 4 }, { "s_cutoff", 4000 },
            { "n2_on", 1 }, { "n2_level", 0.15f }, { "nenv_a", 1.5f }, { "nenv_r", 4 }, { "sx_blur", 0.7f   }, { "m_output", 6.0f }, { "m_volume", -2.6f} } },

        { "Formant Choir", "Organic", {
            { "s_oscmode", 1 }, { "s_wtbank", 2 }, { "s_voicemode", 3 }, { "s_univoices", 3 }, { "s_e1a", 0.5f }, { "s_e1r", 2 },
            { "s_l2_on", 1 }, { "s_l2_rate", 0.15f }, { "sm1_src", (float) SSrc::Lfo2 }, { "sm1_dst", (float) SDst::WtPos }, { "sm1_amt", 0.4f },
            { "fb_on", 1 }, { "fb_type", 7 }, { "fb_cutoff", 900 }, { "fb_res", 0.4f }, { "fb_modamt", 0.3f }, { "fb_modrate", 0.1f },
            { "f_routing", 0 }, { "ch_on", 1 }, { "ch_mode", 1 }, { "rv_mix", 0.3f   }, { "m_output", 4.3f }, { "m_volume", -6.0f} } },

        { "Tape Memory", "Ambient", {
            { "s_o1wave", 1 }, { "s_o2wave", 0 }, { "s_o2coarse", 12 }, { "s_o2level", 0.3f }, { "s_e1a", 0.3f }, { "s_e1r", 2.5f },
            { "sa_on", 1 }, { "sa_mode", 0 }, { "sa_drive", 0.25f },
            { "dl_on", 1 }, { "dl_algo", 1 }, { "dl_wow", 0.4f }, { "dl_flutter", 0.3f }, { "dl_fb", 0.55f }, { "dl_mix", 0.3f },
            { "rv_algo", 1 }, { "rv_decay", 7 }, { "rv_mix", 0.35f   }, { "m_output", -2.5f }, { "m_volume", -6.0f} } },

        { "Spectral Ghosts", "Experimental", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.9f }, { "n1_envamt", 0.6f }, { "n1_send", 1 }, { "n1_route", 4 }, { "c_level", 1 },
            { "nenv_a", 1.0f }, { "nenv_r", 3 }, { "c_on", 1 }, { "c_mode", 1 }, { "sp_harm", 48 }, { "sp_inharm", 0.45f }, { "sp_random", 0.5f },
            { "sp_blur", 0.7f }, { "sx_on", 1 }, { "sx_shift", 12 }, { "sx_mix", 0.3f }, { "rv_algo", 4 }, { "rv_decay", 8 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -1.1f} } },

        { "Sub Boom", "FX", {
            { "s_o1wave", 0 }, { "s_o2level", 0 }, { "s_e3x", 24 }, { "s_e3a", 0.001f }, { "s_e3d", 0.09f }, { "s_e3s", 0 },
            { "s_e1a", 0.001f }, { "s_e1d", 0.6f }, { "s_e1s", 0 }, { "s_e1r", 0.4f }, { "s_sub", 0.4f },
            { "sa_on", 1 }, { "sa_mode", 1 }, { "sa_drive", 0.4f }, { "rv_on", 0   }, { "m_output", 3.2f }, { "m_volume", -6.0f} } },

        { "Sci-Fi Sweep", "FX", {
            { "s_on", 0 }, { "n4_on", 1 }, { "n4_level", 0.5f }, { "n4_color", -0.3f }, { "nenv_a", 0.4f }, { "nenv_r", 2 },
            { "fa_type", 2 }, { "fa_cutoff", 1200 }, { "fa_res", 0.75f }, { "g_l1_on", 1 }, { "g_l1_rate", 0.25f },
            { "gm1_src", (float) GSrc::GLfo1 }, { "gm1_dst", (float) GDst::FACutoff }, { "gm1_amt", 0.5f },
            { "ph_on", 1 }, { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", 3.4f} } },

        { "Marimba Wood", "Organic", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.25f }, { "n1_send", 1 }, { "n1_route", 4 }, { "n1_color", -0.5f },
            { "nenv_a", 0.001f }, { "nenv_d", 0.03f }, { "nenv_s", 0 }, { "nenv_r", 0.05f },
            { "c_on", 1 }, { "c_mode", 0 }, { "r_model", 2 }, { "r_decay", 1.2f }, { "r_damping", 0.7f }, { "r_excite", 0.5f }, { "r_density", 6 },
            { "rv_algo", 0 }, { "rv_mix", 0.2f   }, { "m_output", -0.9f }, { "m_volume", -6.0f} } },

        { "Acid Steps", "Sequences", {
            { "sq_on", 1 }, { "s_voicemode", 2 }, { "s_o1wave", 2 }, { "s_o2level", 0 }, { "s_cutoff", 500 }, { "s_res", 0.7f },
            { "s_fltenv", 0.55f }, { "s_e2d", 0.18f }, { "s_e2s", 0.05f }, { "s_drive", 0.4f }, { "s_glideon", 1 }, { "s_glidetime", 0.05f },
            { "sq2_note", 12 }, { "sq3_slide", 1 }, { "sq4_note", 7 }, { "sq6_note", -5 }, { "sq7_slide", 1 }, { "sq8_note", 12 },
            { "sq10_note", 3 }, { "sq11_ratchet", 2 }, { "sq14_note", 10 }, { "sq15_slide", 1 },
            { "dl_on", 1 }, { "dl_mix", 0.2f }, { "rv_on", 0   }, { "m_output", 5.1f }, { "m_volume", -6.0f} } },

        // ---------------------------------------------------------------- set 2
        { "Frozen Glacier", "Ambient", {
            { "s_o1wave", 5 }, { "s_wtbank", 1 }, { "s_wtpos", 0.4f }, { "s_o2level", 0 }, { "s_e1a", 1.2f }, { "s_e1r", 4 }, { "s_cutoff", 5000 },
            { "n1_on", 1 }, { "n1_level", 0.08f }, { "n1_send", 0.8f }, { "c_on", 1 }, { "c_mode", 1 }, { "sp_freeze", 0 }, { "sp_blur", 0.8f },
            { "rv_algo", 2 }, { "rv_decay", 20 }, { "rv_mix", 0.5f }, { "rqe_on", 1 }, { "rqe_lc", 200 }, { "rqe_hsg", -6 }, { "rqe_mg", 3 }, { "rqe_mf", 2500   }, { "m_output", 6.0f }, { "m_volume", -5.9f} } },

        { "Dub Chords", "Sequences", {
            { "s_o1wave", 3 }, { "s_o2wave", 2 }, { "s_o2fine", 12 }, { "s_cutoff", 1400 }, { "s_res", 0.3f }, { "s_e1d", 0.3f }, { "s_e1s", 0.8f }, { "s_e1r", 0.3f },
            { "pu_on", 1 }, { "pu_wave", 7 }, { "pu_div", 3 }, { "pu_depth", 1 }, { "pu_gate", 0.5f },
            { "pu_c1", 0 }, { "pu_c2", 0 }, { "pu_c3", 1 }, { "pu_c4", 0 }, { "pu_c5", 0 }, { "pu_c6", 0 }, { "pu_c7", 1 }, { "pu_c8", 0.6f },
            { "pu_c9", 0 }, { "pu_c10", 0 }, { "pu_c11", 1 }, { "pu_c12", 0 }, { "pu_c13", 0 }, { "pu_c14", 0.5f }, { "pu_c15", 1 }, { "pu_c16", 0 },
            { "dl_on", 1 }, { "dl_algo", 1 }, { "dl_fb", 0.6f }, { "dl_mix", 0.35f }, { "dfe_on", 1 }, { "dfe_lc", 300 }, { "dfe_hc", 3500 }, { "dfe_mg", 4 },
            { "rv_mix", 0.2f   }, { "m_output", 6.0f }, { "m_volume", -5.5f} } },

        { "Wobble Bass", "Bass", {
            { "s_voicemode", 2 }, { "s_o1wave", 2 }, { "s_o2wave", 3 }, { "s_o2coarse", -12 }, { "s_o2level", 0.7f }, { "s_sub", 0.6f },
            { "s_cutoff", 300 }, { "s_res", 0.5f }, { "s_drive", 0.5f }, { "s_l1_on", 1 }, { "s_l1_sync", 1 }, { "s_l1_div", 3 }, { "s_l1_bipolar", 0 },
            { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Cutoff }, { "sm1_amt", 0.6f }, { "sa_on", 1 }, { "sa_drive", 0.3f }, { "rv_on", 0   }, { "m_output", -4.6f }, { "m_volume", -6.0f} } },

        { "Drawn LFO Pad", "Evolving", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 4 }, { "s_e1a", 0.8f }, { "s_e1r", 3 }, { "s_cutoff", 1800 }, { "s_res", 0.35f },
            { "s_l1_on", 1 }, { "s_l1_wave", 9 }, { "s_l1_sync", 1 }, { "s_l1_div", 0 },
            { "s_l1_u1", 0.9f }, { "s_l1_u2", -0.6f }, { "s_l1_u3", 0.2f }, { "s_l1_u4", -0.9f }, { "s_l1_u5", 0.7f }, { "s_l1_u6", 0.4f }, { "s_l1_u7", -0.3f }, { "s_l1_u8", 1.0f },
            { "s_l1_u9", -0.8f }, { "s_l1_u10", 0.1f }, { "s_l1_u11", 0.6f }, { "s_l1_u12", -0.4f }, { "s_l1_u13", 0.8f }, { "s_l1_u14", -1.0f }, { "s_l1_u15", 0.3f }, { "s_l1_u16", 0.0f },
            { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Cutoff }, { "sm1_amt", 0.35f }, { "ch_on", 1 }, { "rv_decay", 6 }, { "rv_mix", 0.35f   }, { "m_output", 6.0f }, { "m_volume", -3.3f} } },

        { "Tibetan Bowl", "Metallic", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.3f }, { "n2_send", 1 }, { "n2_route", 4 },
            { "nenv_a", 0.001f }, { "nenv_d", 0.06f }, { "nenv_s", 0 }, { "nenv_r", 0.1f },
            { "c_on", 1 }, { "r_model", 1 }, { "r_decay", 9 }, { "r_damping", 0.2f }, { "r_inharm", 0.25f }, { "r_excite", 0.7f }, { "r_density", 10 }, { "r_tune", -12 },
            { "rv_algo", 1 }, { "rv_decay", 6 }, { "rv_mix", 0.3f   }, { "m_output", -4.1f }, { "m_volume", -6.0f} } },

        { "Steel Drum", "Percussion", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.25f }, { "n1_send", 1 }, { "n1_route", 4 }, { "nenv_a", 0.001f }, { "nenv_d", 0.02f }, { "nenv_s", 0 }, { "nenv_r", 0.03f },
            { "c_on", 1 }, { "r_model", 3 }, { "r_decay", 1.4f }, { "r_damping", 0.5f }, { "r_excite", 0.8f }, { "r_density", 14 }, { "r_inharm", -0.3f },
            { "rv_algo", 0 }, { "rv_mix", 0.18f   }, { "m_output", -1.5f }, { "m_volume", -6.0f} } },

        { "Plucked Strings", "Organic", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.3f }, { "n1_send", 1 }, { "n1_route", 4 }, { "n1_color", 0.3f },
            { "nenv_a", 0.001f }, { "nenv_d", 0.015f }, { "nenv_s", 0 }, { "nenv_r", 0.02f },
            { "c_on", 1 }, { "r_model", 4 }, { "r_decay", 2.5f }, { "r_damping", 0.6f }, { "r_excite", 0.9f }, { "r_density", 20 }, { "r_spread", 0.05f },
            { "ch_on", 1 }, { "ch_mix", 0.25f }, { "rv_mix", 0.22f   }, { "m_output", -1.3f }, { "m_volume", -6.0f} } },

        { "Wind Tunnel", "Textures", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.6f }, { "n2_envamt", 0.2f }, { "n2_modamt", 0.6f }, { "n2_modrate", 0.08f },
            { "n4_on", 1 }, { "n4_level", 0.2f }, { "n4_envamt", 0.2f }, { "fa_type", 2 }, { "fa_cutoff", 700 }, { "fa_res", 0.6f }, { "fa_modamt", 0.5f }, { "fa_modrate", 0.06f },
            { "fa_stereo", 0.4f }, { "spa_move", 0.4f }, { "rv_decay", 8 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -1.7f} } },

        { "Geiger Counter", "Sci-Fi", {
            { "s_on", 0 }, { "n6_on", 1 }, { "n6_level", 0.7f }, { "n6_density", 0.25f }, { "n6_color", -0.9f }, { "n6_envamt", 0 }, { "n6_modamt", 0.8f }, { "n6_modrate", 0.2f },
            { "n8_on", 1 }, { "n8_level", 0.15f }, { "n8_envamt", 0 }, { "n8_density", 0.3f }, { "n8_color", 0.8f },
            { "fa_type", 1 }, { "fa_cutoff", 600 }, { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.2f }, { "rv_mix", 0.15f   }, { "m_output", 6.0f }, { "m_volume", 3.1f} } },

        { "Robot Choir", "Digital", {
            { "s_oscmode", 1 }, { "s_wtbank", 2 }, { "s_voicemode", 3 }, { "s_univoices", 3 }, { "s_e1a", 0.2f },
            { "sa_on", 1 }, { "sa_mode", 5 }, { "sa_drive", 0.25f }, { "sa_mix", 0.6f }, { "fb_on", 1 }, { "fb_type", 7 }, { "fb_cutoff", 1500 },
            { "s_l2_on", 1 }, { "s_l2_rate", 0.3f }, { "sm1_src", (float) SSrc::Lfo2 }, { "sm1_dst", (float) SDst::WtPos }, { "sm1_amt", 0.5f },
            { "ph_on", 1 }, { "ph_mix", 0.3f }, { "rv_mix", 0.25f   }, { "m_output", 0.4f }, { "m_volume", -6.0f} } },

        { "Thunder Drone", "Drones", {
            { "s_on", 0 }, { "n3_on", 1 }, { "n3_level", 0.7f }, { "n3_envamt", 0 }, { "n3_modamt", 0.7f }, { "n3_modrate", 0.05f },
            { "n7_on", 1 }, { "n7_level", 0.3f }, { "n7_envamt", 0 }, { "n7_tune", -36 }, { "n7_color", 0.6f },
            { "fa_cutoff", 600 }, { "fa_res", 0.4f }, { "sa_on", 1 }, { "sa_mode", 1 }, { "sa_drive", 0.4f },
            { "rv_algo", 5 }, { "rv_mix", 0.45f }, { "rqe_on", 1 }, { "rqe_hc", 3000 }, { "rqe_lsg", 4   }, { "m_output", -0.2f }, { "m_volume", -6.0f} } },

        { "Hollow Organ", "Analog", {
            { "s_o1wave", 3 }, { "s_o2wave", 0 }, { "s_o2coarse", 12 }, { "s_o2level", 0.5f }, { "s_o3wave", 0 }, { "s_o3coarse", 19 }, { "s_o3level", 0.3f },
            { "s_e1a", 0.01f }, { "s_e1s", 1 }, { "s_e1r", 0.15f }, { "s_cutoff", 6000 }, { "s_fltenv", 0 },
            { "ch_on", 1 }, { "ch_mode", 1 }, { "ch_rate", 5.5f }, { "ch_depth", 0.3f }, { "rv_mix", 0.2f   }, { "m_output", -5.4f }, { "m_volume", -6.0f} } },

        { "Ping Pong Plucks", "Sequences", {
            { "sq_on", 1 }, { "sq_len", 32 }, { "s_o1wave", 2 }, { "s_o2level", 0 }, { "s_e1a", 0.001f }, { "s_e1d", 0.2f }, { "s_e1s", 0 }, { "s_e1r", 0.2f },
            { "s_cutoff", 2500 }, { "s_fltenv", 0.3f }, { "s_e2d", 0.15f }, { "s_e2s", 0 },
            { "sq3_note", 7 }, { "sq5_note", 12 }, { "sq7_note", 3 }, { "sq9_note", 10 }, { "sq11_note", 7 }, { "sq13_note", 15 }, { "sq15_note", 5 },
            { "sq19_note", 5 }, { "sq21_note", 8 }, { "sq23_note", 12 }, { "sq25_note", 3 }, { "sq27_note", 7 }, { "sq29_note", 10 }, { "sq31_note", 14 },
            { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_fb", 0.5f }, { "dl_mix", 0.35f }, { "rv_mix", 0.25f   }, { "m_output", 6.0f }, { "m_volume", 1.0f} } },

        { "Granular Clouds", "Experimental", {
            { "s_oscmode", 1 }, { "s_wtbank", 5 }, { "s_e1a", 0.4f }, { "s_e1r", 2.5f }, { "n6_on", 1 }, { "n6_level", 0.2f }, { "n6_density", 0.3f },
            { "gr_on", 1 }, { "gr_size", 180 }, { "gr_density", 35 }, { "gr_random", 0.7f }, { "gr_pitch", 12 }, { "gr_fb", 0.4f }, { "gr_mix", 0.6f },
            { "rv_decay", 9 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -2.9f} } },

        { "Trailer Hit", "Cinematic", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 6 }, { "s_sub", 0.6f }, { "s_e1a", 0.001f }, { "s_e1d", 2.5f }, { "s_e1s", 0 }, { "s_e1r", 2.5f },
            { "s_e3x", -12 }, { "s_e3a", 0.001f }, { "s_e3d", 0.4f }, { "s_e3s", 0 },
            { "n3_on", 1 }, { "n3_level", 0.5f }, { "nenv_a", 0.001f }, { "nenv_d", 1.5f }, { "nenv_s", 0 }, { "nenv_r", 1.5f },
            { "sa_on", 1 }, { "sa_drive", 0.35f }, { "rv_algo", 2 }, { "rv_decay", 7 }, { "rv_mix", 0.4f   }, { "m_output", 1.3f }, { "m_volume", -6.0f} } },

        { "Laser Zap", "FX", {
            { "s_o1wave", 2 }, { "s_o2level", 0 }, { "s_e3x", 48 }, { "s_e3a", 0.001f }, { "s_e3d", 0.25f }, { "s_e3s", 0 },
            { "s_e1a", 0.001f }, { "s_e1d", 0.3f }, { "s_e1s", 0 }, { "s_e1r", 0.3f }, { "s_res", 0.6f },
            { "ph_on", 1 }, { "ph_mode", 2 }, { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", 3.4f} } },

        { "Mellow Keys", "Lush Pads", {
            { "s_o1wave", 1 }, { "s_o2wave", 0 }, { "s_o2coarse", 12 }, { "s_o2level", 0.25f }, { "s_e1a", 0.005f }, { "s_e1d", 1.5f }, { "s_e1s", 0.4f }, { "s_e1r", 1.2f },
            { "s_cutoff", 3500 }, { "s_drift", 0.2f }, { "ch_on", 1 }, { "ch_mix", 0.3f }, { "dl_on", 1 }, { "dl_mix", 0.15f }, { "rv_decay", 4 }, { "rv_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", -4.3f} } },

        { "Spectral Choir", "Cinematic", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.4f }, { "n2_send", 1 }, { "n2_route", 4 }, { "nenv_a", 0.8f }, { "nenv_r", 3 },
            { "c_on", 1 }, { "c_mode", 1 }, { "sp_harm", 40 }, { "sp_hspread", 0.1f }, { "sp_oddeven", -0.3f }, { "sp_tilt", -0.5f }, { "sp_blur", 0.5f },
            { "fb_on", 1 }, { "fb_type", 7 }, { "fb_cutoff", 700 }, { "fb_modamt", 0.3f }, { "fb_modrate", 0.12f }, { "f_routing", 0 },
            { "rv_algo", 2 }, { "rv_decay", 10 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", 1.8f} } },

        { "Broken Radio", "Experimental", {
            { "s_o1wave", 2 }, { "s_cutoff", 2500 }, { "n8_on", 1 }, { "n8_level", 0.25f }, { "n8_modamt", 0.8f }, { "n8_density", 0.5f },
            { "sa_on", 1 }, { "sa_mode", 4 }, { "sa_drive", 0.4f }, { "fa_type", 2 }, { "fa_cutoff", 1500 }, { "fa_res", 0.5f },
            { "sx_on", 1 }, { "sx_fshift", 120 }, { "sx_mix", 0.4f }, { "dl_on", 1 }, { "dl_mix", 0.2f   }, { "m_output", -6.4f }, { "m_volume", -6.0f} } },

        { "Infinite Bells", "Evolving", {
            { "itx_on", 1 }, { "itx_amount", 0.7f }, { "s_o1wave", 5 }, { "s_wtbank", 3 }, { "s_wtpos", 0.8f }, { "s_o2level", 0 },
            { "s_e1a", 0.001f }, { "s_e1d", 1.2f }, { "s_e1s", 0.1f }, { "s_e1r", 2 }, { "c_on", 1 }, { "r_model", 1 }, { "r_decay", 4 }, { "s_send", 0.4f   }, { "m_output", -5.8f }, { "m_volume", -6.0f} } },

        // ---------------------------------------------------------------- set 3
        { "Velvet Strings", "Lush Pads", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 6 }, { "s_ssdetune", 0.25f }, { "s_cutoff", 2200 }, { "s_e1a", 1.4f }, { "s_e1r", 4 },
            { "s_e2a", 2 }, { "s_fltenv", 0.25f }, { "n2_on", 1 }, { "n2_level", 0.06f }, { "nenv_a", 1.5f }, { "nenv_r", 4 },
            { "ch_on", 1 }, { "ch_mode", 2 }, { "rv_algo", 1 }, { "rv_decay", 7 }, { "rv_mix", 0.4f }, { "rqe_on", 1 }, { "rqe_lc", 150 }, { "rqe_hsg", -4   }, { "m_output", 6.0f }, { "m_volume", -5.8f} } },
        { "Glass Pad", "Lush Pads", {
            { "s_o1wave", 5 }, { "s_wtbank", 3 }, { "s_wtpos", 0.3f }, { "s_o2wave", 5 }, { "s_o2coarse", 12 }, { "s_o2level", 0.35f },
            { "s_e1a", 0.9f }, { "s_e1r", 3.5f }, { "s_l1_on", 1 }, { "s_l1_rate", 0.2f }, { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::WtPos }, { "sm1_amt", 0.3f },
            { "c_on", 1 }, { "r_model", 1 }, { "r_decay", 3 }, { "s_send", 0.3f }, { "rv_decay", 8 }, { "rv_mix", 0.4f   }, { "m_output", -12.3f }, { "m_volume", -6.0f} } },
        { "Analog Sunrise", "Lush Pads", {
            { "s_o1wave", 2 }, { "s_o2wave", 4 }, { "s_o2fine", -8 }, { "s_o2pw", 0.3f }, { "s_voicemode", 3 }, { "s_univoices", 3 },
            { "s_e1a", 2.5f }, { "s_e1r", 4 }, { "s_cutoff", 900 }, { "s_fltenv", 0.4f }, { "s_e2a", 3.5f }, { "s_e2s", 0.6f },
            { "s_l3_on", 1 }, { "s_l3_rate", 0.3f }, { "sm1_src", (float) SSrc::Lfo3 }, { "sm1_dst", (float) SDst::PW }, { "sm1_amt", 0.4f },
            { "ch_on", 1 }, { "rv_decay", 6 }, { "rv_mix", 0.35f   }, { "m_output", -6.2f }, { "m_volume", -6.0f} } },

        { "Horizon Swell", "Cinematic", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 5 }, { "s_e1a", 3 }, { "s_e1r", 5 }, { "s_cutoff", 600 }, { "s_fltenv", 0.6f },
            { "s_e2a", 4 }, { "s_e2s", 0.9f }, { "n1_on", 1 }, { "n1_level", 0.1f }, { "n1_send", 0.7f }, { "nenv_a", 3 }, { "nenv_r", 5 },
            { "c_on", 1 }, { "c_mode", 1 }, { "sp_harm", 24 }, { "rv_algo", 2 }, { "rv_decay", 14 }, { "rv_mix", 0.45f   }, { "m_output", 6.0f }, { "m_volume", -5.8f} } },
        { "Dark Matter", "Cinematic", {
            { "s_o1wave", 2 }, { "s_o2wave", 2 }, { "s_o2coarse", -12 }, { "s_o2fine", 6 }, { "s_sub", 0.5f }, { "s_cutoff", 350 }, { "s_res", 0.4f },
            { "s_e1a", 1.5f }, { "s_e1r", 3 }, { "n3_on", 1 }, { "n3_level", 0.25f }, { "n3_envamt", 0.5f },
            { "sa_on", 1 }, { "sa_mode", 1 }, { "sa_drive", 0.3f }, { "rv_algo", 2 }, { "rv_decay", 10 }, { "rv_mix", 0.35f }, { "rqe_on", 1 }, { "rqe_hc", 4000   }, { "m_output", -1.9f }, { "m_volume", -6.0f} } },

        { "Ocean Floor", "Ambient", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.5f }, { "n2_envamt", 0 }, { "n2_modamt", 0.5f }, { "n2_modrate", 0.07f }, { "n2_color", -0.4f },
            { "fa_cutoff", 900 }, { "fa_res", 0.3f }, { "fa_modamt", 0.4f }, { "fa_modrate", 0.05f }, { "spa_move", 0.5f },
            { "rv_algo", 2 }, { "rv_decay", 12 }, { "rv_mix", 0.45f   }, { "m_output", 5.4f }, { "m_volume", -6.0f} } },
        { "Soft Focus", "Ambient", {
            { "s_o1wave", 0 }, { "s_o2wave", 1 }, { "s_o2coarse", 12 }, { "s_o2level", 0.3f }, { "s_e1a", 0.6f }, { "s_e1r", 3 },
            { "gr_on", 1 }, { "gr_size", 250 }, { "gr_density", 15 }, { "gr_random", 0.5f }, { "gr_mix", 0.45f },
            { "dl_on", 1 }, { "dl_algo", 5 }, { "dl_mix", 0.25f }, { "rv_decay", 9 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -5.0f} } },

        { "Kalimba", "Organic", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.3f }, { "n1_send", 1 }, { "n1_route", 4 }, { "nenv_a", 0.001f }, { "nenv_d", 0.01f }, { "nenv_s", 0 }, { "nenv_r", 0.02f },
            { "c_on", 1 }, { "r_model", 0 }, { "r_decay", 1.6f }, { "r_damping", 0.6f }, { "r_excite", 0.9f }, { "r_density", 6 }, { "r_tune", 12 },
            { "rv_algo", 0 }, { "rv_mix", 0.2f   }, { "m_output", -0.6f }, { "m_volume", -6.0f} } },
        { "Breathing Flute", "Organic", {
            { "s_o1wave", 0 }, { "s_o2wave", 1 }, { "s_o2coarse", 12 }, { "s_o2level", 0.15f }, { "s_e1a", 0.08f }, { "s_e1r", 0.3f },
            { "n2_on", 1 }, { "n2_level", 0.12f }, { "nenv_a", 0.08f }, { "nenv_r", 0.3f }, { "fb_on", 1 }, { "fb_type", 2 }, { "fb_cutoff", 2500 },
            { "s_l1_on", 1 }, { "s_l1_rate", 5 }, { "s_l1_delay", 0.3f }, { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Pitch }, { "sm1_amt", 0.006f },
            { "rv_mix", 0.3f   }, { "m_output", -1.1f }, { "m_volume", -6.0f} } },

        { "Gong", "Metallic", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.4f }, { "n1_send", 1 }, { "n1_route", 4 }, { "n1_color", -0.5f }, { "nenv_a", 0.001f }, { "nenv_d", 0.05f }, { "nenv_s", 0 }, { "nenv_r", 0.1f },
            { "c_on", 1 }, { "r_model", 6 }, { "r_decay", 12 }, { "r_damping", 0.3f }, { "r_inharm", 0.5f }, { "r_excite", 1 }, { "r_density", 24 }, { "r_tune", -24 },
            { "rv_algo", 1 }, { "rv_decay", 5 }, { "rv_mix", 0.3f   }, { "m_output", -9.5f }, { "m_volume", -6.0f} } },
        { "Chime Field", "Metallic", {
            { "s_on", 0 }, { "n5_on", 1 }, { "n5_level", 0.15f }, { "n5_send", 1 }, { "n5_route", 4 }, { "nenv_a", 0.001f }, { "nenv_d", 0.03f }, { "nenv_s", 0 }, { "nenv_r", 0.05f },
            { "c_on", 1 }, { "r_model", 0 }, { "r_decay", 5 }, { "r_excite", 0.7f }, { "r_density", 8 }, { "r_tune", 24 },
            { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.25f }, { "rv_decay", 6 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", -3.3f} } },

        { "FM Bell Keys", "Digital", {
            { "s_o1wave", 0 }, { "s_o2wave", 0 }, { "s_o2coarse", 19 }, { "s_o2fine", 0 }, { "s_fm", 0.45f }, { "s_o1level", 0.3f }, { "s_o2level", 0.8f },
            { "s_e1a", 0.001f }, { "s_e1d", 1.5f }, { "s_e1s", 0.2f }, { "s_e1r", 1.2f }, { "s_e4a", 0.001f }, { "s_e4d", 0.8f }, { "s_e4s", 0.1f },
            { "sm1_src", (float) SSrc::Env4 }, { "sm1_dst", (float) SDst::FM }, { "sm1_amt", 0.4f }, { "ch_on", 1 }, { "rv_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", -5.6f} } },
        { "8-Bit Arcade", "Digital", {
            { "s_o1wave", 4 }, { "s_o1pw", 0.25f }, { "s_o2level", 0 }, { "s_cutoff", 20000 }, { "s_fltenv", 0 }, { "s_e1a", 0.001f }, { "s_e1s", 0.7f }, { "s_e1r", 0.05f },
            { "ar_on", 1 }, { "ar_mode", 0 }, { "ar_div", 5 }, { "ar_oct", 2 }, { "sa_on", 1 }, { "sa_mode", 5 }, { "sa_drive", 0.15f }, { "rv_on", 0   }, { "m_output", -6.6f }, { "m_volume", -6.0f} } },

        { "Reese Bass", "Bass", {
            { "s_voicemode", 4 }, { "s_univoices", 4 }, { "s_unidetune", 0.35f }, { "s_o1wave", 2 }, { "s_o2wave", 2 }, { "s_o2fine", 18 }, { "s_sub", 0.5f },
            { "s_cutoff", 700 }, { "s_res", 0.2f }, { "s_drive", 0.4f }, { "s_e1r", 0.15f }, { "rv_on", 0 }, { "ph_on", 1 }, { "ph_mix", 0.25f   }, { "m_output", 1.4f }, { "m_volume", -6.0f} } },
        { "Pluck Bass", "Bass", {
            { "s_voicemode", 1 }, { "s_o1wave", 3 }, { "s_o2level", 0 }, { "s_sub", 0.6f }, { "s_cutoff", 300 }, { "s_res", 0.25f }, { "s_fltenv", 0.55f },
            { "s_e2d", 0.15f }, { "s_e2s", 0 }, { "s_e1d", 0.35f }, { "s_e1s", 0.3f }, { "s_e1r", 0.1f }, { "rv_on", 0   }, { "m_output", 6.0f }, { "m_volume", -2.5f} } },
        { "Resonant Sub", "Bass", {
            { "s_on", 1 }, { "s_o1wave", 0 }, { "s_o2level", 0 }, { "s_sub", 0.5f }, { "s_e1r", 0.2f },
            { "n1_on", 1 }, { "n1_level", 0.15f }, { "n1_send", 1 }, { "n1_route", 4 }, { "nenv_a", 0.001f }, { "nenv_d", 0.04f }, { "nenv_s", 0 }, { "nenv_r", 0.05f },
            { "c_on", 1 }, { "r_model", 5 }, { "r_decay", 0.8f }, { "r_excite", 0.5f }, { "r_density", 6 }, { "rv_on", 0   }, { "m_output", -7.0f }, { "m_volume", -6.0f} } },

        { "Static Field", "Experimental", {
            { "s_on", 0 }, { "n8_on", 1 }, { "n8_level", 0.3f }, { "n8_envamt", 0.3f }, { "n8_density", 0.8f }, { "n8_color", 0.5f }, { "n8_modamt", 0.4f },
            { "n7_on", 1 }, { "n7_level", 0.2f }, { "n7_send", 0.6f }, { "c_on", 1 }, { "c_mode", 2 }, { "sx_on", 1 }, { "sx_blur", 0.8f }, { "sx_mix", 0.5f },
            { "rv_algo", 4 }, { "rv_mix", 0.4f   }, { "m_output", -5.0f }, { "m_volume", -6.0f} } },
        { "Feedback Loops", "Experimental", {
            { "s_o1wave", 1 }, { "s_e1a", 0.01f }, { "s_e1d", 0.4f }, { "s_e1s", 0.2f }, { "dl_on", 1 }, { "dl_algo", 5 }, { "dl_fb", 0.85f }, { "dl_moddepth", 0.4f },
            { "dl_mix", 0.5f }, { "dfe_on", 1 }, { "dfe_mg", 6 }, { "dfe_mf", 1800 }, { "dfe_mq", 3 }, { "dfe_lc", 200 }, { "sx_on", 1 }, { "sx_fb", 0.4f }, { "sx_shift", 7 }, { "sx_mix", 0.3f   }, { "m_output", 5.8f }, { "m_volume", -6.0f} } },

        { "Tribal Toms", "Percussion", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.4f }, { "n1_send", 1 }, { "n1_route", 4 }, { "n1_color", -0.7f }, { "nenv_a", 0.001f }, { "nenv_d", 0.02f }, { "nenv_s", 0 }, { "nenv_r", 0.03f },
            { "c_on", 1 }, { "r_model", 3 }, { "r_decay", 0.7f }, { "r_damping", 0.7f }, { "r_excite", 1 }, { "r_density", 10 }, { "r_tune", -24 },
            { "sa_on", 1 }, { "sa_drive", 0.2f }, { "rv_algo", 0 }, { "rv_mix", 0.15f   }, { "m_output", -1.2f }, { "m_volume", -6.0f} } },
        { "Noise Snare", "Percussion", {
            { "s_o1wave", 1 }, { "s_o2level", 0 }, { "s_e1a", 0.001f }, { "s_e1d", 0.08f }, { "s_e1s", 0 }, { "s_e1r", 0.08f }, { "s_e3x", 12 }, { "s_e3d", 0.03f }, { "s_e3s", 0 },
            { "n1_on", 1 }, { "n1_level", 0.5f }, { "nenv_a", 0.001f }, { "nenv_d", 0.15f }, { "nenv_s", 0 }, { "nenv_r", 0.12f },
            { "fb_on", 1 }, { "fb_type", 1 }, { "fb_cutoff", 400 }, { "rv_algo", 3 }, { "rv_decay", 1.2f }, { "rv_mix", 0.2f   }, { "m_output", 6.0f }, { "m_volume", -4.2f} } },

        { "Trance Gate", "Sequences", {
            { "s_oscmode", 2 }, { "s_voicemode", 3 }, { "s_univoices", 5 }, { "s_cutoff", 3500 },
            { "pu_on", 1 }, { "pu_wave", 7 }, { "pu_div", 4 }, { "pu_depth", 1 }, { "pu_gate", 0.7f },
            { "pu_c1", 1 }, { "pu_c2", 0 }, { "pu_c3", 1 }, { "pu_c4", 1 }, { "pu_c5", 0 }, { "pu_c6", 1 }, { "pu_c7", 0 }, { "pu_c8", 1 },
            { "pu_c9", 1 }, { "pu_c10", 0 }, { "pu_c11", 1 }, { "pu_c12", 1 }, { "pu_c13", 0 }, { "pu_c14", 1 }, { "pu_c15", 1 }, { "pu_c16", 0 },
            { "dl_on", 1 }, { "dl_mix", 0.2f }, { "rv_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", -4.2f} } },
        { "Berlin Sequence", "Sequences", {
            { "sq_on", 1 }, { "sq_len", 16 }, { "s_voicemode", 1 }, { "s_o1wave", 2 }, { "s_o2wave", 4 }, { "s_o2coarse", 12 }, { "s_o2level", 0.3f },
            { "s_cutoff", 700 }, { "s_res", 0.45f }, { "s_fltenv", 0.4f }, { "s_e2d", 0.12f }, { "s_e2s", 0 }, { "s_e1d", 0.2f }, { "s_e1s", 0.2f },
            { "sq2_note", 12 }, { "sq3_note", 7 }, { "sq4_on", 1 }, { "sq4_note", 10 }, { "sq6_note", 12 }, { "sq7_note", 3 }, { "sq8_on", 1 }, { "sq8_note", 5 },
            { "sq10_note", 12 }, { "sq11_note", 7 }, { "sq12_on", 1 }, { "sq12_note", 15 }, { "sq14_note", 12 }, { "sq15_note", 10 }, { "sq16_on", 1 }, { "sq16_note", 7 },
            { "g_l1_on", 1 }, { "g_l1_rate", 0.03f }, { "gm1_src", (float) GSrc::GLfo1 }, { "gm1_dst", (float) GDst::SynthCutoff }, { "gm1_amt", 0.25f },
            { "dl_on", 1 }, { "dl_algo", 1 }, { "dl_mix", 0.25f }, { "rv_mix", 0.25f   }, { "m_output", 6.0f }, { "m_volume", 1.2f} } },

        { "Evolving Choir", "Evolving", {
            { "s_oscmode", 1 }, { "s_wtbank", 2 }, { "s_voicemode", 3 }, { "s_univoices", 4 }, { "s_evolve", 0.7f }, { "s_evolverate", 0.05f },
            { "s_e1a", 1.5f }, { "s_e1r", 4 }, { "c_on", 1 }, { "c_mode", 1 }, { "s_send", 0.4f }, { "sp_harm", 20 }, { "sp_blur", 0.7f },
            { "g_l2_on", 1 }, { "g_l2_rate", 0.04f }, { "gm1_src", (float) GSrc::GLfo2 }, { "gm1_dst", (float) GDst::SpTilt }, { "gm1_amt", 0.4f },
            { "rv_algo", 2 }, { "rv_decay", 12 }, { "rv_mix", 0.4f   }, { "m_output", 4.4f }, { "m_volume", -6.0f} } },
        { "Chaos Garden", "Evolving", {
            { "s_on", 0 }, { "n7_on", 1 }, { "n7_level", 0.2f }, { "n7_envamt", 0.4f }, { "n7_send", 1 }, { "n7_route", 4 }, { "n6_on", 1 }, { "n6_level", 0.2f }, { "n6_send", 0.6f },
            { "c_on", 1 }, { "c_mode", 2 }, { "r_model", 1 }, { "sp_harm", 16 },
            { "gm1_src", (float) GSrc::Chaos }, { "gm1_dst", (float) GDst::CoreBlend }, { "gm1_amt", 0.5f },
            { "gm2_src", (float) GSrc::Chaos }, { "gm2_dst", (float) GDst::SpaRotation }, { "gm2_amt", 0.5f },
            { "rv_decay", 8 }, { "rv_mix", 0.4f   }, { "m_output", -5.0f }, { "m_volume", -6.0f} } },

        { "Deep Space Drone", "Drones", {
            { "s_oscmode", 1 }, { "s_wtbank", 1 }, { "s_wtpos", 0.7f }, { "s_e1a", 3 }, { "s_e1r", 6 }, { "s_evolve", 0.5f }, { "s_cutoff", 1500 },
            { "n3_on", 1 }, { "n3_level", 0.2f }, { "n3_envamt", 0 }, { "rv_algo", 5 }, { "rv_mix", 0.5f }, { "sx_on", 1 }, { "sx_blur", 0.9f }, { "sx_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", -5.7f} } },
        { "Harmonic Drone", "Drones", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.5f }, { "n2_envamt", 0 }, { "n2_send", 1 }, { "n2_route", 4 },
            { "c_on", 1 }, { "c_mode", 1 }, { "c_poly", 0 }, { "sp_harm", 32 }, { "sp_hspread", 0.05f }, { "sp_oddeven", -0.6f }, { "sp_blur", 0.85f },
            { "gl_on", 1 }, { "gl_time", 1.5f }, { "rv_algo", 2 }, { "rv_decay", 15 }, { "rv_mix", 0.4f   }, { "m_output", 6.0f }, { "m_volume", 1.6f} } },

        { "Alien Radio", "Sci-Fi", {
            { "s_o1wave", 0 }, { "s_o2wave", 0 }, { "s_o2coarse", 7 }, { "s_fm", 0.6f }, { "s_l1_on", 1 }, { "s_l1_wave", 8 }, { "s_l1_rate", 3 },
            { "sm1_src", (float) SSrc::Lfo1 }, { "sm1_dst", (float) SDst::Pitch }, { "sm1_amt", 0.2f }, { "sx_on", 1 }, { "sx_fshift", -240 }, { "sx_mix", 0.5f },
            { "dl_on", 1 }, { "dl_algo", 3 }, { "dl_mix", 0.3f   }, { "m_output", 1.4f }, { "m_volume", -6.0f} } },
        { "Starship Hum", "Sci-Fi", {
            { "s_o1wave", 3 }, { "s_o2wave", 2 }, { "s_o2coarse", -12 }, { "s_o2fine", 3 }, { "s_cutoff", 400 }, { "s_res", 0.6f }, { "s_e1a", 1 }, { "s_e1r", 2 },
            { "n4_on", 1 }, { "n4_level", 0.08f }, { "n4_envamt", 0.5f }, { "fa_type", 6 }, { "fa_cutoff", 110 }, { "fa_res", 0.7f },
            { "ph_on", 1 }, { "ph_rate", 0.05f }, { "rv_mix", 0.3f   }, { "m_output", 2.6f }, { "m_volume", -6.0f} } },

        { "Vintage Poly", "Analog", {
            { "s_o1wave", 2 }, { "s_o2wave", 4 }, { "s_o2fine", 6 }, { "s_o2pw", 0.4f }, { "s_cutoff", 2200 }, { "s_res", 0.2f }, { "s_fltenv", 0.3f },
            { "s_e2d", 0.6f }, { "s_e2s", 0.3f }, { "s_e1a", 0.01f }, { "s_e1r", 0.6f }, { "s_drift", 0.35f }, { "ch_on", 1 }, { "rv_mix", 0.22f   }, { "m_output", -2.5f }, { "m_volume", -6.0f} } },
        { "Sync Lead", "Analog", {
            { "s_voicemode", 1 }, { "s_o1wave", 2 }, { "s_o1level", 0.3f }, { "s_o2wave", 2 }, { "s_sync", 1 }, { "s_o2level", 0.8f },
            { "s_e3a", 0.001f }, { "s_e3d", 0.35f }, { "s_e3s", 0 }, { "sm1_src", (float) SSrc::Env3 }, { "sm1_dst", (float) SDst::O2Pitch }, { "sm1_amt", 0.6f },
            { "s_cutoff", 5000 }, { "s_glideon", 1 }, { "s_glidetime", 0.05f }, { "dl_on", 1 }, { "dl_mix", 0.2f   }, { "m_output", 2.6f }, { "m_volume", -6.0f} } },

        { "Riser", "FX", {
            { "s_on", 0 }, { "n1_on", 1 }, { "n1_level", 0.6f }, { "nenv_a", 2.5f }, { "nenv_r", 0.5f }, { "fa_type", 2 }, { "fa_cutoff", 300 }, { "fa_res", 0.6f },
            { "g_e1a", 2.5f }, { "g_e1s", 1 }, { "gm1_src", (float) GSrc::GEnv1 }, { "gm1_dst", (float) GDst::FACutoff }, { "gm1_amt", 0.8f },
            { "ph_on", 1 }, { "rv_decay", 6 }, { "rv_mix", 0.35f   }, { "m_output", 6.0f }, { "m_volume", -1.5f} } },
        { "Impact Boom", "FX", {
            { "s_o1wave", 0 }, { "s_o2level", 0 }, { "s_sub", 0.7f }, { "s_e3x", -24 }, { "s_e3a", 0.001f }, { "s_e3d", 1.2f }, { "s_e3s", 0 },
            { "s_e1a", 0.001f }, { "s_e1d", 2.5f }, { "s_e1s", 0 }, { "s_e1r", 2 }, { "n3_on", 1 }, { "n3_level", 0.4f }, { "nenv_a", 0.001f }, { "nenv_d", 1.5f }, { "nenv_s", 0 },
            { "sa_on", 1 }, { "sa_mode", 0 }, { "sa_drive", 0.45f }, { "rv_algo", 2 }, { "rv_decay", 6 }, { "rv_mix", 0.3f   }, { "m_output", -1.8f }, { "m_volume", -6.0f} } },

        { "Rain Texture", "Textures", {
            { "s_on", 0 }, { "n6_on", 1 }, { "n6_level", 0.5f }, { "n6_density", 0.7f }, { "n6_color", -0.6f }, { "n6_envamt", 0 }, { "n6_width", 1 },
            { "n2_on", 1 }, { "n2_level", 0.15f }, { "n2_envamt", 0 }, { "fa_type", 1 }, { "fa_cutoff", 300 }, { "rv_algo", 1 }, { "rv_decay", 3 }, { "rv_mix", 0.3f   }, { "m_output", 6.0f }, { "m_volume", -0.1f} } },
        { "Crystal Dust", "Textures", {
            { "s_on", 0 }, { "n6_on", 1 }, { "n6_level", 0.2f }, { "n6_density", 0.3f }, { "n6_send", 1 }, { "n6_route", 4 }, { "n6_color", -0.8f },
            { "c_on", 1 }, { "r_model", 1 }, { "r_decay", 4 }, { "r_excite", 0.2f }, { "gr_on", 1 }, { "gr_pitch", 12 }, { "gr_mix", 0.4f },
            { "rv_algo", 4 }, { "rv_decay", 8 }, { "rv_mix", 0.45f   }, { "m_output", 6.0f }, { "m_volume", -3.6f} } },

        { "Wood Pipes", "Organic", {
            { "s_on", 0 }, { "n2_on", 1 }, { "n2_level", 0.35f }, { "n2_send", 1 }, { "n2_route", 4 }, { "nenv_a", 0.05f }, { "nenv_s", 0.7f }, { "nenv_r", 0.3f },
            { "c_on", 1 }, { "r_model", 5 }, { "r_decay", 0.6f }, { "r_damping", 0.5f }, { "r_density", 8 }, { "r_gain", 0.7f }, { "rv_mix", 0.3f   }, { "m_output", -11.7f }, { "m_volume", -6.0f} } },
        { "Tape Choir", "Ambient", {
            { "s_oscmode", 1 }, { "s_wtbank", 2 }, { "s_wtpos", 0.5f }, { "s_e1a", 0.7f }, { "s_e1r", 3 }, { "s_drift", 0.4f },
            { "sa_on", 1 }, { "sa_mode", 0 }, { "sa_drive", 0.2f }, { "dl_on", 1 }, { "dl_algo", 1 }, { "dl_wow", 0.6f }, { "dl_flutter", 0.4f }, { "dl_mix", 0.3f },
            { "rv_decay", 7 }, { "rv_mix", 0.35f   }, { "m_output", 0.2f }, { "m_volume", -6.0f} } },
        { "Ring Mod Bells", "Metallic", {
            { "s_o1wave", 0 }, { "s_o2wave", 0 }, { "s_o2coarse", 17 }, { "s_o2fine", 30 }, { "s_fm", 0.8f }, { "s_o1level", 0 },
            { "s_e1a", 0.001f }, { "s_e1d", 2 }, { "s_e1s", 0 }, { "s_e1r", 2 }, { "dl_on", 1 }, { "dl_mix", 0.2f }, { "rv_decay", 5 }, { "rv_mix", 0.35f   }, { "m_output", 6.0f }, { "m_volume", -0.3f} } },
        { "Micro Glitch", "Digital", {
            { "s_on", 0 }, { "n8_on", 1 }, { "n8_level", 0.4f }, { "n8_density", 0.4f }, { "n8_modamt", 1 }, { "nenv_a", 0.001f }, { "nenv_d", 0.1f }, { "nenv_s", 0.3f },
            { "gr_on", 1 }, { "gr_size", 30 }, { "gr_density", 60 }, { "gr_random", 1 }, { "gr_mix", 0.5f }, { "dl_on", 1 }, { "dl_divl", 5 }, { "dl_divr", 4 }, { "dl_mix", 0.25f   }, { "m_output", 6.0f }, { "m_volume", 6.0f} } },
        { "Warm Brass Pad", "Analog", {
            { "s_o1wave", 2 }, { "s_o2wave", 2 }, { "s_o2fine", -10 }, { "s_voicemode", 3 }, { "s_univoices", 2 }, { "s_cutoff", 1200 }, { "s_fltenv", 0.35f },
            { "s_e2a", 0.4f }, { "s_e2d", 1.5f }, { "s_e2s", 0.5f }, { "s_e1a", 0.25f }, { "s_e1r", 1.5f }, { "ch_on", 1 }, { "rv_decay", 4 }, { "rv_mix", 0.3f   }, { "m_output", 0.6f }, { "m_volume", -6.0f} } },
        { "Shimmer Keys", "Cinematic", {
            { "s_o1wave", 1 }, { "s_o2wave", 0 }, { "s_o2coarse", 12 }, { "s_o2level", 0.3f }, { "s_e1d", 1.2f }, { "s_e1s", 0.3f }, { "s_e1r", 1.5f },
            { "rv_algo", 4 }, { "rv_decay", 10 }, { "rv_mix", 0.45f }, { "rpe_on", 1 }, { "rpe_lc", 400   }, { "m_output", 6.0f }, { "m_volume", -4.2f} } },
    };
    return presets;
}
