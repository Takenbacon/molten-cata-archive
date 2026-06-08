/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRANSPORTS_H
#define TRANSPORTS_H

#include "GameObject.h"
#include "TransportMgr.h"
#include "VehicleDefines.h"

struct CreatureData;

class Transport : public GameObject, public TransportBase
{
    public:
        typedef std::set<WorldObject*> PassengerSet;

        Transport()
            : isMoving_(true)
            , pendingStop_(false)
            , passengerTeleportItr_(passengers_.end())
        { }

        ~Transport() { }

        void CleanupsBeforeDelete(bool finalCleanup = true) override;

        virtual void Update(uint32 diff) { }

        void BuildUpdate(UpdateDataMapType& data_map) override;

        void AddPassenger(WorldObject* passenger);
        void RemovePassenger(WorldObject* passenger);
        PassengerSet const& GetPassengers() const { return passengers_; }

        Creature* CreateNPCPassenger(uint32 guid, CreatureData const* data);
        GameObject* CreateGOPassenger(uint32 guid, GameObjectData const* data);

        /**
        * @fn bool Transport::SummonPassenger(uint64, Position const&, TempSummonType, SummonPropertiesEntry const*, uint32, Unit*, uint32, uint32)
        *
        * @brief Temporarily summons a creature as passenger on this transport.
        *
        * @param entry Id of the creature from creature_template table
        * @param pos Initial position of the creature (transport offsets)
        * @param summonType
        * @param properties
        * @param duration Determines how long the creauture will exist in world depending on @summonType (in milliseconds)
        * @param summoner Summoner of the creature (for AI purposes)
        * @param spellId
        * @param vehId If set, this value overrides vehicle id from creature_template that the creature will use
        *
        * @return Summoned creature.
        */
        TempSummon* SummonPassenger(uint32 entry, Position const& pos, TempSummonType summonType, SummonPropertiesEntry const* properties = NULL, uint32 duration = 0, Unit* summoner = NULL, uint32 spellId = 0, uint32 vehId = 0);

        GameObject* SummonGOPassenger(uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, uint32 respawnTime = 0, WorldObject* summoner = NULL, uint32 phaseMask = 1, GOState state = GO_STATE_READY);
        GameObject* SummonGOPassenger(uint32 entry, GOPosition const& pos, uint32 respawnTime = 0, WorldObject* summoner = NULL, uint32 phaseMask = 1, GOState state = GO_STATE_READY)
        {
            return SummonGOPassenger(entry, pos.x, pos.y, pos.z, pos.ang, pos.rotation0, pos.rotation1, pos.rotation2, pos.rotation3, respawnTime, summoner, phaseMask, state);
        }

        /// This method transforms supplied transport offsets into global coordinates
        void CalculatePassengerPosition(float& x, float& y, float& z, float* o = NULL) const override
        {
            TransportBase::CalculatePassengerPosition(x, y, z, o, GetPositionX(), GetPositionY(), GetPositionZ(), GetOrientation());
        }

        /// This method transforms supplied global coordinates into local offsets
        void CalculatePassengerOffset(float& x, float& y, float& z, float* o = NULL) const override
        {
            TransportBase::CalculatePassengerOffset(x, y, z, o, GetPositionX(), GetPositionY(), GetPositionZ(), GetOrientation());
        }

        void UpdatePosition(float x, float y, float z, float o);

        void UpdatePassengersPositions(PassengerSet& passengers);

        //! Needed when transport moves from inactive to active grid
        void LoadStaticPassengers();

        //! Needed when transport enters inactive grid
        void UnloadStaticPassengers();

        //! Helpers to know if stop frame was reached
        bool IsMoving() const { return isMoving_; }
        void SetMoving(bool val) { isMoving_ = val; }

    protected:
        PassengerSet passengers_;
        PassengerSet staticPassengers_;
        PassengerSet::iterator passengerTeleportItr_;

        bool isMoving_;
        bool pendingStop_;
};

class MOTransport : public Transport
{
        friend MOTransport* TransportMgr::CreateMOTransport(uint32, uint32, Map*, uint32);

        MOTransport();
    public:
        typedef std::set<WorldObject*> PassengerSet;
        ~MOTransport();

        void Update(uint32 diff) override;
        void DelayedUpdate(uint32 diff);

        bool Create(uint32 guidlow, uint32 entry, uint32 mapid, float x, float y, float z, float ang, uint32 animprogress);

        int32 GetPathProgress() const override;
        uint32 GetTransportPeriod() const { return GetUInt32Value(GAMEOBJECT_LEVEL); }
        void SetPeriod(uint32 period) { SetUInt32Value(GAMEOBJECT_LEVEL, period); }
        uint32 GetTimer() const { return GetGOValue()->Transport.PathProgress; }
        uint32 GetTrasnportMapId() const { return GetGOInfo()->moTransport.mapID; }

        KeyFrameVec const& GetKeyFrames() const { return transportInfo_->keyFrames; }

        void EnableMovement(bool enabled);

        void SetDelayedAddModelToMap() { delayedAddModel_ = true; }

        MOTransportTemplate const* GetMOTransportTemplate() const { return transportInfo_; }

    private:
        void MoveToNextWaypoint();
        float CalculateSegmentPos(float perc);
        bool TeleportTransport(uint32 newMapid, float x, float y, float z, float o);
        void DelayedTeleportTransport();
        void DoEventIfAny(KeyFrame const& node, bool departure);

        MOTransportTemplate const* transportInfo_;

        KeyFrameVec::const_iterator currentFrame_;
        KeyFrameVec::const_iterator nextFrame_;
        TimeTrackerSmall positionChangeTimer_;

        //! These are needed to properly control events triggering only once for each frame
        bool triggeredArrivalEvent_;
        bool triggeredDepartureEvent_;

        bool delayedAddModel_;
        bool delayedTeleport_;
};

class SimpleTransport : public Transport
{
        friend SimpleTransport* TransportMgr::CreateSimpleTransport(uint32, uint32, float, float, float, float, float, float, float, float, Map*, uint32, bool);
        friend SimpleTransport* TransportMgr::CreateSimpleTransport(SimpleTransportTemplate const*);

        SimpleTransport();
    public:
        typedef std::set<WorldObject*> PassengerSet;
        ~SimpleTransport();

        void Update(uint32 diff) override;

        bool Create(uint32 originalGUID, uint32 guidlow, uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, bool autoMove = true);

        void SetAutoMove(bool move) { autoMove_ = move; }

        void TransportMoveToStage(uint32 stage);

        uint32 GetTransportPeriod() const;

        uint32 GetTotalStageCount() const { return stopFrames_->size(); }

        uint32 GetStageTimer(uint32 stageId) const { return stopFrames_->at(stageId); }

        int32 GetPathProgress() const override;

        uint32 GetCurrentStage() const { return GetGoState() - GO_STATE_TRANSPORT_SPECIAL; }

        float GetStationaryX() const override;
        float GetStationaryY() const override;
        float GetStationaryZ() const override;
        float GetStationaryO() const override;

    private:
        uint32 originalGUID_;

        TransportAnimation const* animationInfo_;
        std::vector<uint32>* stopFrames_;

        uint32 currentSeg_;
        uint32 currRotationSeg_;
        uint32 segmentUpdateTimer_;
        uint32 rotationUpdateTimer_;
        uint32 stageUpdateTimer_;
        uint32 timeToNextStage_;

        bool stageIncrease_;
        bool autoMove_;
        bool segmentIncrease_;
        bool stoppable_;
};

#endif
